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

#include "gucefDEVICECONTROL_CIBinarySensor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBinarySensorState::CBinarySensorState( void )
    : hasValue( false )
    , isOn( false )
    , supportedCommands()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CBinarySensorState::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    node.SetAttribute( "state", CORE::CString( hasValue ? ( isOn ? "on" : "off" ) : "unknown" ) );
}

/*-------------------------------------------------------------------------*/

bool
CBinarySensorState::operator==( const CBinarySensorState& other ) const
{GUCEF_TRACE;
    return hasValue == other.hasValue && isOn == other.isOn;
}

/*-------------------------------------------------------------------------*/

bool
CBinarySensorState::operator!=( const CBinarySensorState& other ) const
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
