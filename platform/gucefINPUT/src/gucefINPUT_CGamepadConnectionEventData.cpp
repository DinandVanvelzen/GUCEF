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

#include "gucefINPUT_CGamepadConnectionEventData.h"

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

CGamepadConnectionEventData::CGamepadConnectionEventData( Int32 deviceId, const CGamepadDescriptor& descriptor )
    : CORE::CICloneable()
    , m_deviceId( deviceId )
    , m_descriptor( descriptor )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGamepadConnectionEventData::~CGamepadConnectionEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32 CGamepadConnectionEventData::GetDeviceId( void ) const {GUCEF_TRACE; return m_deviceId; }
const CGamepadDescriptor& CGamepadConnectionEventData::GetDescriptor( void ) const {GUCEF_TRACE; return m_descriptor; }

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGamepadConnectionEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGamepadConnectionEventData( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
