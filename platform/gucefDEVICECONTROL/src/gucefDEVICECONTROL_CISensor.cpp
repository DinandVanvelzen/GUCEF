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

#include "gucefDEVICECONTROL_CISensor.h"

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

CSensorState::CSensorState( void )
    : hasValue( false )
    , isNumeric( false )
    , numericValue( 0.0 )
    , textValue()
    , unit()
    , stateClass()
    , supportedCommands()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CSensorState::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    if ( !hasValue )
        node.SetAttribute( "state", CORE::CString( "unknown" ) );
    else
    if ( isNumeric )
        node.SetAttribute( "state", CORE::CVariant( numericValue ) );
    else
        node.SetAttribute( "state", textValue );
    if ( !unit.IsNULLOrEmpty() )
        node.SetAttribute( "unit_of_measurement", unit );
    if ( !stateClass.IsNULLOrEmpty() )
        node.SetAttribute( "state_class", stateClass );
}

/*-------------------------------------------------------------------------*/

bool
CSensorState::operator==( const CSensorState& other ) const
{GUCEF_TRACE;
    return hasValue == other.hasValue && isNumeric == other.isNumeric && numericValue == other.numericValue &&
           textValue == other.textValue && unit == other.unit && stateClass == other.stateClass;
}

/*-------------------------------------------------------------------------*/

bool
CSensorState::operator!=( const CSensorState& other ) const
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
