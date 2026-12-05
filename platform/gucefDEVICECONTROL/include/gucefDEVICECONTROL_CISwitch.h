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

#ifndef GUCEF_DEVICECONTROL_CISWITCH_H
#define GUCEF_DEVICECONTROL_CISWITCH_H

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

class GUCEF_DEVICECONTROL_EXPORT_CPP CSwitchState
{
    public:

    static const char* CommandTurnOn;           /**< "turn_on" */
    static const char* CommandTurnOff;          /**< "turn_off" */
    static const char* CommandToggle;           /**< "toggle" */

    bool isKnown;                               /**< false: the backend does not know whether it is on */
    bool isOn;
    CORE::CString::StringSet supportedCommands;     /**< all three unless the backend says otherwise */

    CSwitchState( void );

    void ToDataNode( CORE::CDataNode& node ) const;

    bool operator==( const CSwitchState& other ) const;
    bool operator!=( const CSwitchState& other ) const;
};

/*-------------------------------------------------------------------------*/

/** Something that is on or off: a relay, a smart plug (device class "outlet"), a setting of a device */
class GUCEF_DEVICECONTROL_EXPORT_CPP CISwitch : public CICapability
{
    public:

    virtual CSwitchState GetSwitchState( void ) const = 0;

    virtual CDeviceCommandHandlePtr TurnOn( const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr TurnOff( const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr Toggle( const CDeviceCaller& caller ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CISWITCH_H ? */
