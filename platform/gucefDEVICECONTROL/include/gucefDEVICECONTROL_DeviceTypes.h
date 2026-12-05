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

#ifndef GUCEF_DEVICECONTROL_DEVICETYPES_H
#define GUCEF_DEVICECONTROL_DEVICETYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <set>

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_DEVICECONTROL_MACROS_H
#include "gucefDEVICECONTROL_macros.h"
#define GUCEF_DEVICECONTROL_MACROS_H
#endif /* GUCEF_DEVICECONTROL_MACROS_H ? */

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

/** Whether a device or capability can be reached now. Apart from its state: a light that is off is available */
enum EDeviceAvailability
{
    DEVICE_AVAILABILITY_UNKNOWN = 0 ,   /**< nothing heard yet */
    DEVICE_AVAILABILITY_AVAILABLE   ,
    DEVICE_AVAILABILITY_UNAVAILABLE
};

/** What a capability is for: the primary function of the device, a setting, or information about the device itself */
enum EDeviceCategory
{
    DEVICE_CATEGORY_PRIMARY = 0 ,
    DEVICE_CATEGORY_CONFIG      ,
    DEVICE_CATEGORY_DIAGNOSTIC
};

GUCEF_DEVICECONTROL_EXPORT_CPP const char* DeviceAvailabilityToString( EDeviceAvailability availability );
GUCEF_DEVICECONTROL_EXPORT_CPP const char* DeviceCategoryToString( EDeviceCategory category );

/** Adds an array child 'name' with the texts as values */
GUCEF_DEVICECONTROL_EXPORT_CPP void AddStringArray( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringVector& values );
GUCEF_DEVICECONTROL_EXPORT_CPP void AddStringArray( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringSet& values );

/** The text values of an array node; nothing for GUCEF_NULL */
GUCEF_DEVICECONTROL_EXPORT_CPP void ReadStringArray( const CORE::CDataNode* arrayNode, CORE::CString::StringVector& values );

/*-------------------------------------------------------------------------*/

/** The names of the capability types: the entity domains of the Home Assistant vocabulary */
class GUCEF_DEVICECONTROL_EXPORT_CPP CCapabilityTypeNames
{
    public:

    static const CORE::CString MediaPlayer;     /**< "media_player" */
    static const CORE::CString Light;           /**< "light" */
    static const CORE::CString Switch;          /**< "switch" */
    static const CORE::CString Sensor;          /**< "sensor" */
    static const CORE::CString BinarySensor;    /**< "binary_sensor" */
};

/*-------------------------------------------------------------------------*/

/** Availability with when the backend last heard from the device and, when unavailable, why */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceAvailability
{
    public:

    EDeviceAvailability availability;
    CORE::CDateTime lastSeen;               /**< UTC; unset (year 0) when never heard from */
    CORE::CString reason;                   /**< why it is unavailable, empty otherwise */

    CDeviceAvailability( void );
    CDeviceAvailability( EDeviceAvailability value, const CORE::CString& why = CORE::CString::Empty );

    bool IsAvailable( void ) const;

    /** { "availability", "lastSeen", "reason" } as attributes of 'node' */
    void ToDataNode( CORE::CDataNode& node ) const;

    bool operator==( const CDeviceAvailability& other ) const;
    bool operator!=( const CDeviceAvailability& other ) const;
};

/*-------------------------------------------------------------------------*/

/** Where something is: a path of places of any depth, outermost first ("House", "Ground floor", "Kitchen") */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceLocation
{
    public:

    CORE::CString::StringVector path;

    bool IsEmpty( void ) const;

    /** The places joined with " / " */
    CORE::CString ToString( void ) const;

    /** Whether one of the places has this name, case insensitive */
    bool Contains( const CORE::CString& placeName ) const;

    bool operator==( const CDeviceLocation& other ) const;
};

/*-------------------------------------------------------------------------*/

/**
 *  Who is asking. The application that takes the request sets it from what it knows of the requester (the chat
 *  account, the bearer token of an MCP client, a wall panel), never from the request itself.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceCaller
{
    public:

    static const CORE::CString SystemSubject;      /**< "system": the application itself */

    CORE::CString subject;                  /**< "matrix:@alice:example.org", "bearer:jarvis", "system" */
    CORE::CString::StringSet roles;         /**< what the application gave the requester, "adult", "child", "guest" */
    bool isAuthenticated;
    bool isSharedDevice;                    /**< the request comes from a device more people use (wall panel, Echo) */

    CDeviceCaller( void );
    CDeviceCaller( const CORE::CString& subjectName, bool authenticated );

    bool HasRole( const CORE::CString& role ) const;

    /** The application itself, authenticated, with the role "system" */
    static CDeviceCaller System( void );
};

/*-------------------------------------------------------------------------*/

/** Who or what caused a state change, as far as it is known */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceStateCause
{
    public:

    CORE::CString subject;                  /**< the caller of the command of this module that caused it; empty when not ours */
    CORE::CString commandId;                /**< that command */
    CORE::CString backendContextId;         /**< the backend's own id of the change */
    CORE::CString backendParentContextId;   /**< the backend's id of what led to the change, when it says */
    CORE::CString backendUserId;            /**< the user of the backend that caused it, when the backend says */

    bool IsOurCommand( void ) const;

    void ToDataNode( CORE::CDataNode& node ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_DEVICETYPES_H ? */
