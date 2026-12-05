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

#ifndef GUCEF_DEVICECONTROL_CILIGHT_H
#define GUCEF_DEVICECONTROL_CILIGHT_H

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

/** The typed state of a light with its ranges and modes */
class GUCEF_DEVICECONTROL_EXPORT_CPP CLightState
{
    public:

    static const char* CommandTurnOn;           /**< "turn_on", optionally with "brightness" 0..255, "brightness_pct" 0..100, "color_temp_kelvin", "rgb_color" [r,g,b] */
    static const char* CommandTurnOff;          /**< "turn_off" */
    static const char* CommandToggle;           /**< "toggle" */

    bool isKnown;                               /**< false: the backend does not know whether it is on */
    bool isOn;
    bool hasBrightness;
    UInt8 brightness;                           /**< 0..255, valid when hasBrightness and on */
    CORE::CString colorMode;                    /**< "onoff", "brightness", "color_temp", "hs", "rgb", "xy", ... */
    CORE::CString::StringVector supportedColorModes;
    bool hasColorTemp;
    UInt32 colorTempKelvin;
    UInt32 minColorTempKelvin;
    UInt32 maxColorTempKelvin;
    bool hasRgb;
    UInt8 rgb[ 3 ];
    CORE::CString::StringSet supportedCommands;

    CLightState( void );

    /** Whether the supported color modes allow setting the brightness */
    bool IsDimmable( void ) const;

    void ToDataNode( CORE::CDataNode& node ) const;

    bool operator==( const CLightState& other ) const;
    bool operator!=( const CLightState& other ) const;
};

/*-------------------------------------------------------------------------*/

/** What to set when turning on a light; what is not set stays as it is */
class GUCEF_DEVICECONTROL_EXPORT_CPP CLightTurnOnSettings
{
    public:

    bool setBrightness;
    UInt8 brightnessPercent;                    /**< 0..100 */
    bool setColorTemp;
    UInt32 colorTempKelvin;
    bool setRgb;
    UInt8 rgb[ 3 ];

    CLightTurnOnSettings( void );
};

/*-------------------------------------------------------------------------*/

class GUCEF_DEVICECONTROL_EXPORT_CPP CILight : public CICapability
{
    public:

    virtual CLightState GetLightState( void ) const = 0;

    virtual CDeviceCommandHandlePtr TurnOn( const CDeviceCaller& caller ) = 0;
    virtual CDeviceCommandHandlePtr TurnOn( const CLightTurnOnSettings& settings, const CDeviceCaller& caller ) = 0;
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

#endif /* GUCEF_DEVICECONTROL_CILIGHT_H ? */
