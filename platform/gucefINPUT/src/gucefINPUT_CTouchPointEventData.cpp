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

#include "gucefINPUT_CTouchPointEventData.h"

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

CTouchPointEventData::CTouchPointEventData( Int32 deviceId, Int32 contextId, const CTouchPoint& point )
    : CORE::CICloneable()
    , m_deviceId( deviceId )
    , m_contextId( contextId )
    , m_point( point )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTouchPointEventData::~CTouchPointEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32 CTouchPointEventData::GetDeviceId( void ) const {GUCEF_TRACE; return m_deviceId; }
Int32 CTouchPointEventData::GetContextId( void ) const {GUCEF_TRACE; return m_contextId; }
const CTouchPoint& CTouchPointEventData::GetPoint( void ) const {GUCEF_TRACE; return m_point; }

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CTouchPointEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CTouchPointEventData( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
