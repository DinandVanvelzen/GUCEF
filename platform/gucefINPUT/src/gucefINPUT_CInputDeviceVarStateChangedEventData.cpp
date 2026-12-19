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

#include "gucefINPUT_CInputDeviceVarStateChangedEventData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputDeviceVarStateChangedEventData::CInputDeviceVarStateChangedEventData( const Int32 deviceID, const UInt32 index, const Float32 value )
    : CORE::CICloneable()
    , m_deviceID( deviceID )
    , m_index( index )
    , m_value( value )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputDeviceVarStateChangedEventData::~CInputDeviceVarStateChangedEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32 CInputDeviceVarStateChangedEventData::GetDeviceID( void ) const {GUCEF_TRACE; return m_deviceID; }
UInt32 CInputDeviceVarStateChangedEventData::GetIndex( void ) const {GUCEF_TRACE; return m_index; }
Float32 CInputDeviceVarStateChangedEventData::GetValue( void ) const {GUCEF_TRACE; return m_value; }

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CInputDeviceVarStateChangedEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CInputDeviceVarStateChangedEventData( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
