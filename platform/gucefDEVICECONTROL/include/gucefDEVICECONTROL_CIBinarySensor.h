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

#ifndef GUCEF_DEVICECONTROL_CIBINARYSENSOR_H
#define GUCEF_DEVICECONTROL_CIBINARYSENSOR_H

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

class GUCEF_DEVICECONTROL_EXPORT_CPP CBinarySensorState
{
    public:

    bool hasValue;                              /**< false while the sensor has no reading */
    bool isOn;                                  /**< the meaning follows the device class: motion seen, door open, ... */
    CORE::CString::StringSet supportedCommands;     /**< always empty: a sensor takes no commands */

    CBinarySensorState( void );

    void ToDataNode( CORE::CDataNode& node ) const;

    bool operator==( const CBinarySensorState& other ) const;
    bool operator!=( const CBinarySensorState& other ) const;
};

/*-------------------------------------------------------------------------*/

/** A sensor that is on or off: motion, door, window, smoke, ... (GetDeviceClass()) */
class GUCEF_DEVICECONTROL_EXPORT_CPP CIBinarySensor : public CICapability
{
    public:

    virtual CBinarySensorState GetBinarySensorState( void ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CIBINARYSENSOR_H ? */
