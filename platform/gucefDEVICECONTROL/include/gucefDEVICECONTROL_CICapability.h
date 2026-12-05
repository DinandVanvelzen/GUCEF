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

#ifndef GUCEF_DEVICECONTROL_CICAPABILITY_H
#define GUCEF_DEVICECONTROL_CICAPABILITY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_DEVICECONTROL_CDEVICECOMMAND_H
#include "gucefDEVICECONTROL_CDeviceCommand.h"
#define GUCEF_DEVICECONTROL_CDEVICECOMMAND_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECOMMAND_H ? */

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
 *  One thing a device can do or tell: play media, give light, measure a temperature. A device has one or more.
 *  The typed interfaces (CIMediaPlayer, CILight, ...) derive from this one; GetType() says which applies.
 *
 *  Referenced by GetCapabilityId(): permanent, given by the backend, unchanged by renames. All members are thread safe.
 *  The commands do not check who is asking: CDeviceAccess does that for callers from outside the application.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CICapability
{
    public:

    virtual ~CICapability() {}

    virtual const CORE::CString& GetCapabilityId( void ) const = 0;

    virtual const CORE::CString& GetDeviceId( void ) const = 0;

    /** One of CCapabilityTypeNames, or the backend's domain name for a type without a typed interface */
    virtual const CORE::CString& GetType( void ) const = 0;

    /** Whether one of the typed interfaces applies (false: only the raw state is known) */
    virtual bool IsTyped( void ) const = 0;

    /** What the backend calls it now; can change when someone renames it */
    virtual CORE::CString GetBackendCapabilityId( void ) const = 0;

    virtual CORE::CString GetName( void ) const = 0;

    /** The device class of the vocabulary: "speaker", "tv", "outlet", "temperature", "motion", empty when none */
    virtual CORE::CString GetDeviceClass( void ) const = 0;

    virtual EDeviceCategory GetCategory( void ) const = 0;

    virtual CDeviceAvailability GetAvailability( void ) const = 0;

    /** When the state last changed, UTC */
    virtual CORE::CDateTime GetLastChanged( void ) const = 0;

    /** The commands it takes in its current configuration */
    virtual void GetCommandNames( CORE::CString::StringVector& commands ) const = 0;

    /** The typed state as a data tree: "state" plus the members of the typed state of the capability type */
    virtual void GetStateAsDataNode( CORE::CDataNode& state ) const = 0;

    /** The state as the backend gave it */
    virtual void GetRawState( CORE::CString& state, CORE::CDataNode& attributes ) const = 0;

    /**
     *  Issues a command by name with the parameters of the vocabulary. Returns at once; the handle follows the progress.
     *  An unknown command or a command the capability does not take gives a failed handle.
     */
    virtual CDeviceCommandHandlePtr Execute( const CORE::CString& command   ,
                                             const CORE::CDataNode& params  ,
                                             const CDeviceCaller& caller    ,
                                             UInt32 timeoutInMs = CDeviceCommand::DefaultTimeoutInMs ) = 0;
};

typedef CORE::CTSharedPtr< CICapability, MT::CMutex > CICapabilityPtr;
typedef std::vector< CICapabilityPtr > TCapabilityVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CICAPABILITY_H ? */
