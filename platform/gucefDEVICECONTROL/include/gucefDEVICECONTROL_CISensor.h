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

#ifndef GUCEF_DEVICECONTROL_CISENSOR_H
#define GUCEF_DEVICECONTROL_CISENSOR_H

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

/** A measured value: a number with its unit, or a text */
class GUCEF_DEVICECONTROL_EXPORT_CPP CSensorState
{
    public:

    bool hasValue;                              /**< false while the sensor has no reading */
    bool isNumeric;
    Float64 numericValue;
    CORE::CString textValue;                    /**< the reading as text, also for a numeric one */
    CORE::CString unit;                         /**< "°C", "%", "W", "kWh", empty when none */
    CORE::CString stateClass;                   /**< "measurement", "total", "total_increasing", empty when none */
    CORE::CString::StringSet supportedCommands;     /**< always empty: a sensor takes no commands */

    CSensorState( void );

    void ToDataNode( CORE::CDataNode& node ) const;

    bool operator==( const CSensorState& other ) const;
    bool operator!=( const CSensorState& other ) const;
};

/*-------------------------------------------------------------------------*/

/** A sensor: temperature, humidity, power, energy, ... (GetDeviceClass()) */
class GUCEF_DEVICECONTROL_EXPORT_CPP CISensor : public CICapability
{
    public:

    virtual CSensorState GetSensorState( void ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CISENSOR_H ? */
