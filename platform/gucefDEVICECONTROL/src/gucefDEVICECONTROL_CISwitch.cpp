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

#include "gucefDEVICECONTROL_CISwitch.h"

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

const char* CSwitchState::CommandTurnOn = "turn_on";
const char* CSwitchState::CommandTurnOff = "turn_off";
const char* CSwitchState::CommandToggle = "toggle";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSwitchState::CSwitchState( void )
    : isKnown( false )
    , isOn( false )
    , supportedCommands()
{GUCEF_TRACE;
    supportedCommands.insert( CommandTurnOn );
    supportedCommands.insert( CommandTurnOff );
    supportedCommands.insert( CommandToggle );
}

/*-------------------------------------------------------------------------*/

void
CSwitchState::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    node.SetAttribute( "state", CORE::CString( isKnown ? ( isOn ? "on" : "off" ) : "unknown" ) );
    AddStringArray( node, "commands", supportedCommands );
}

/*-------------------------------------------------------------------------*/

bool
CSwitchState::operator==( const CSwitchState& other ) const
{GUCEF_TRACE;
    return isKnown == other.isKnown && isOn == other.isOn && supportedCommands == other.supportedCommands;
}

/*-------------------------------------------------------------------------*/

bool
CSwitchState::operator!=( const CSwitchState& other ) const
{GUCEF_TRACE;
    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
