/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#include <string.h>

#include "gucefINPUT_CInputDevice.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CInputDevice::BoolStateChangedEvent = "GUCEF::INPUT::CInputDevice::BoolStateChangedEvent";
const CORE::CEvent CInputDevice::VarStateChangedEvent = "GUCEF::INPUT::CInputDevice::VarStateChangedEvent";
const char* CInputDevice::DeviceType = "GUCEF::INPUT::CInputDevice";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CInputDevice::RegisterEvents( void )
{GUCEF_TRACE;

    BoolStateChangedEvent.Initialize();
    VarStateChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CInputDevice::CInputDevice( CInputDriver& inputDriver, const Int32 deviceID )
    : CAbstractInputDevice()
    , m_inputDriver( &inputDriver )
    , m_deviceID( deviceID )
    , m_boolStates()
    , m_varStates()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CInputDevice::~CInputDevice()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CInputDevice::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::INPUT::CInputDevice";
    return typeName;
}

/*-------------------------------------------------------------------------*/

Int32 CInputDevice::GetDeviceID( void ) const {GUCEF_TRACE; return m_deviceID; }
const CInputDevice::TBooleanStates& CInputDevice::GetBoolStates( void ) const {GUCEF_TRACE; return m_boolStates; }
const CInputDevice::TVariableStates& CInputDevice::GetVarStates( void ) const {GUCEF_TRACE; return m_varStates; }
CInputDriver* CInputDevice::GetInputDriver( void ) {GUCEF_TRACE; return m_inputDriver; }

/*-------------------------------------------------------------------------*/

bool
CInputDevice::GetBoolState( const UInt32 index ) const
{GUCEF_TRACE;

    TBooleanStates::const_iterator i = m_boolStates.find( index );
    return i != m_boolStates.end() && (*i).second;
}

/*-------------------------------------------------------------------------*/

Float32
CInputDevice::GetVarState( const UInt32 index ) const
{GUCEF_TRACE;

    TVariableStates::const_iterator i = m_varStates.find( index );
    return i != m_varStates.end() ? (*i).second : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CInputDevice::SetBoolState( const UInt32 index, const bool state )
{GUCEF_TRACE;

    bool& current = m_boolStates[ index ];
    if ( current == state )
        return;
    current = state;
    CInputDeviceBoolStateChangedEventData eData( m_deviceID, index, state );
    NotifyObservers( BoolStateChangedEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void
CInputDevice::SetVarState( const UInt32 index, const Float32 value )
{GUCEF_TRACE;

    TVariableStates::iterator i = m_varStates.find( index );
    if ( i != m_varStates.end() && (*i).second == value )
        return;
    m_varStates[ index ] = value;
    CInputDeviceVarStateChangedEventData eData( m_deviceID, index, value );
    NotifyObservers( VarStateChangedEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void
CInputDevice::ResetStates( void )
{GUCEF_TRACE;

    for ( TBooleanStates::iterator i=m_boolStates.begin(); i!=m_boolStates.end(); ++i )
        if ( (*i).second )
            SetBoolState( (*i).first, false );
    for ( TVariableStates::iterator i=m_varStates.begin(); i!=m_varStates.end(); ++i )
        if ( 0.0f != (*i).second )
            SetVarState( (*i).first, 0.0f );
}

/*-------------------------------------------------------------------------*/

const char*
CInputDevice::GetDeviceType( void ) const
{GUCEF_TRACE;

    return DeviceType;
}

/*-------------------------------------------------------------------------*/

bool
CInputDevice::IsDeviceType( const char* deviceType ) const
{GUCEF_TRACE;

    return GUCEF_NULL != deviceType && 0 == strcmp( deviceType, DeviceType );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
