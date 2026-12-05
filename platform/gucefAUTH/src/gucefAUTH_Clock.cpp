/*
 *  gucefAUTH: GUCEF module providing player and service authentication through external identity providers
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

#include "gucefAUTH_Clock.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUTH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static volatile UInt64 g_monotonicClockOffsetInMs = 0;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
SetMonotonicClockOffsetInMs( UInt64 offsetInMs )
{GUCEF_TRACE;

    g_monotonicClockOffsetInMs = offsetInMs;
}

/*-------------------------------------------------------------------------*/

UInt64
GetMonotonicClockOffsetInMs( void )
{GUCEF_TRACE;

    return g_monotonicClockOffsetInMs;
}

/*-------------------------------------------------------------------------*/

IEpochClock::IEpochClock( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

IEpochClock::~IEpochClock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CSystemEpochClock::GetUnixEpochTimeInMs( void ) const
{GUCEF_TRACE;

    return AUTH::GetUnixEpochTimeInMs();
}

/*-------------------------------------------------------------------------*/

const CSystemEpochClock&
CSystemEpochClock::Instance( void )
{GUCEF_TRACE;

    static const CSystemEpochClock clock;
    return clock;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUTH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
