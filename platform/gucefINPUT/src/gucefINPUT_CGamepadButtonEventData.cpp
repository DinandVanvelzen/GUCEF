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

#include "gucefINPUT_CGamepadButtonEventData.h"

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

CGamepadButtonEventData::CGamepadButtonEventData( Int32 deviceId, EGamepadButton button, bool pressed, UInt64 timestampInMicroseconds )
    : CORE::CICloneable()
    , m_deviceId( deviceId )
    , m_button( button )
    , m_pressed( pressed )
    , m_timestamp( timestampInMicroseconds )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGamepadButtonEventData::~CGamepadButtonEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32 CGamepadButtonEventData::GetDeviceId( void ) const {GUCEF_TRACE; return m_deviceId; }
EGamepadButton CGamepadButtonEventData::GetButton( void ) const {GUCEF_TRACE; return m_button; }
bool CGamepadButtonEventData::GetPressedState( void ) const {GUCEF_TRACE; return m_pressed; }
UInt64 CGamepadButtonEventData::GetTimestampInMicroseconds( void ) const {GUCEF_TRACE; return m_timestamp; }

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGamepadButtonEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGamepadButtonEventData( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
