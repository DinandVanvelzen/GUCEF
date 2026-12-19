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

#include "gucefINPUT_CInputManualClock.h"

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

CInputManualClock::CInputManualClock( UInt64 startInMicroseconds )
    : CIInputClock()
    , m_time( startInMicroseconds )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputManualClock::~CInputManualClock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64 CInputManualClock::GetTimeInMicroseconds( void ) const {GUCEF_TRACE; return m_time; }
void CInputManualClock::SetTimeInMicroseconds( UInt64 time ) {GUCEF_TRACE; m_time = time; }
void CInputManualClock::AdvanceMicroseconds( UInt64 delta ) {GUCEF_TRACE; m_time += delta; }
void CInputManualClock::AdvanceMilliseconds( UInt32 delta ) {GUCEF_TRACE; m_time += (UInt64) delta * 1000; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
