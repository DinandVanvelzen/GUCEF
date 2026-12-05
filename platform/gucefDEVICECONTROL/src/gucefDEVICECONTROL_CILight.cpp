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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefDEVICECONTROL_CILight.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CLightState::CommandTurnOn = "turn_on";
const char* CLightState::CommandTurnOff = "turn_off";
const char* CLightState::CommandToggle = "toggle";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLightState::CLightState( void )
    : isKnown( false )
    , isOn( false )
    , hasBrightness( false )
    , brightness( 0 )
    , colorMode()
    , supportedColorModes()
    , hasColorTemp( false )
    , colorTempKelvin( 0 )
    , minColorTempKelvin( 0 )
    , maxColorTempKelvin( 0 )
    , hasRgb( false )
    , supportedCommands()
{GUCEF_TRACE;
    rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 0;
}

/*-------------------------------------------------------------------------*/

bool
CLightState::IsDimmable( void ) const
{GUCEF_TRACE;
    for ( size_t i=0; i<supportedColorModes.size(); ++i )
    {
        const CORE::CString& mode = supportedColorModes[ i ];
        if ( "onoff" != mode && "unknown" != mode )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CLightState::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    node.SetAttribute( "state", CORE::CString( isKnown ? ( isOn ? "on" : "off" ) : "unknown" ) );
    if ( hasBrightness && isOn )
    {
        node.SetAttribute( "brightness", (UInt32) brightness );
        node.SetAttribute( "brightness_pct", (UInt32) ( ( brightness * 100 + 127 ) / 255 ) );
    }
    if ( !colorMode.IsNULLOrEmpty() )
        node.SetAttribute( "color_mode", colorMode );
    if ( !supportedColorModes.empty() )
        AddStringArray( node, "supported_color_modes", supportedColorModes );
    if ( hasColorTemp && isOn )
        node.SetAttribute( "color_temp_kelvin", colorTempKelvin );
    if ( 0 != minColorTempKelvin || 0 != maxColorTempKelvin )
    {
        node.SetAttribute( "min_color_temp_kelvin", minColorTempKelvin );
        node.SetAttribute( "max_color_temp_kelvin", maxColorTempKelvin );
    }
    if ( hasRgb && isOn )
    {
        CORE::CDataNode* color = node.AddChild( "rgb_color", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 i=0; i<3; ++i )
            color->AddValueAsChild( CORE::CVariant( (UInt32) rgb[ i ] ) );
    }
    AddStringArray( node, "commands", supportedCommands );
}

/*-------------------------------------------------------------------------*/

bool
CLightState::operator==( const CLightState& other ) const
{GUCEF_TRACE;
    return isKnown == other.isKnown && isOn == other.isOn && hasBrightness == other.hasBrightness &&
           brightness == other.brightness && colorMode == other.colorMode &&
           supportedColorModes == other.supportedColorModes && hasColorTemp == other.hasColorTemp &&
           colorTempKelvin == other.colorTempKelvin && minColorTempKelvin == other.minColorTempKelvin &&
           maxColorTempKelvin == other.maxColorTempKelvin && hasRgb == other.hasRgb &&
           rgb[ 0 ] == other.rgb[ 0 ] && rgb[ 1 ] == other.rgb[ 1 ] && rgb[ 2 ] == other.rgb[ 2 ] &&
           supportedCommands == other.supportedCommands;
}

/*-------------------------------------------------------------------------*/

bool
CLightState::operator!=( const CLightState& other ) const
{GUCEF_TRACE;
    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

CLightTurnOnSettings::CLightTurnOnSettings( void )
    : setBrightness( false )
    , brightnessPercent( 0 )
    , setColorTemp( false )
    , colorTempKelvin( 0 )
    , setRgb( false )
{GUCEF_TRACE;
    rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
