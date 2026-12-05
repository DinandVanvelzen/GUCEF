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

#ifndef GUCEF_DEVICECONTROL_CIDEVICE_H
#define GUCEF_DEVICECONTROL_CIDEVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DEVICECONTROL_CICAPABILITY_H
#include "gucefDEVICECONTROL_CICapability.h"
#define GUCEF_DEVICECONTROL_CICAPABILITY_H
#endif /* GUCEF_DEVICECONTROL_CICAPABILITY_H ? */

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

/** What is known of a device apart from its capabilities */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceInfo
{
    public:

    CORE::CString deviceId;                 /**< permanent: "<backend name>:<the backend's permanent id>" */
    CORE::CString name;                     /**< the one display name */
    CORE::CString manufacturer;
    CORE::CString model;
    CORE::CString swVersion;
    CORE::CString parentDeviceId;           /**< the device this one is part of or reached through; empty for a top level device */
    CDeviceLocation location;
    CORE::CString::StringSet labels;
    CORE::CString backendName;              /**< the configured backend instance that serves it */
    CORE::CString backendDeviceId;          /**< the backend's own id */

    CDeviceInfo( void );

    /** { "deviceId", "name", ..., "location": [..], "labels": [..] } */
    void ToDataNode( CORE::CDataNode& node ) const;

    bool operator==( const CDeviceInfo& other ) const;
    bool operator!=( const CDeviceInfo& other ) const;
};

/*-------------------------------------------------------------------------*/

/**
 *  One device or sub-device (a channel, a zone) in the device tree. What it can do is asked through its capabilities.
 *  Referenced by GetDeviceId(): permanent, unchanged by renames. All members are thread safe.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CIDevice
{
    public:

    virtual ~CIDevice() {}

    virtual const CORE::CString& GetDeviceId( void ) const = 0;

    virtual CDeviceInfo GetInfo( void ) const = 0;

    /** Available when one of its capabilities is; unavailable with the reason otherwise */
    virtual CDeviceAvailability GetAvailability( void ) const = 0;

    virtual void GetCapabilities( TCapabilityVector& capabilities ) const = 0;

    virtual CICapabilityPtr GetCapability( const CORE::CString& capabilityId ) const = 0;

    /** The first capability of the type, for devices that have one of it */
    virtual CICapabilityPtr GetCapabilityOfType( const CORE::CString& capabilityType ) const = 0;

    /** Needed by the registry template: the class name */
    virtual const CORE::CString& GetClassTypeName( void ) const = 0;
};

typedef CORE::CTSharedPtr< CIDevice, MT::CMutex > CIDevicePtr;
typedef std::vector< CIDevicePtr > TDeviceVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CIDEVICE_H ? */
