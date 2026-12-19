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

#ifndef GUCEF_INPUT_CINPUTMANUALCLOCK_H
#define GUCEF_INPUT_CINPUTMANUALCLOCK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CIINPUTCLOCK_H
#include "gucefINPUT_CIInputClock.h"
#define GUCEF_INPUT_CIINPUTCLOCK_H
#endif /* GUCEF_INPUT_CIINPUTCLOCK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A clock that moves only when told: scripted input, replays and tests */
class GUCEF_INPUT_PUBLIC_CPP CInputManualClock : public CIInputClock
{
    public:

    CInputManualClock( UInt64 startInMicroseconds = 0 );

    virtual ~CInputManualClock();

    virtual UInt64 GetTimeInMicroseconds( void ) const GUCEF_VIRTUAL_OVERRIDE;

    void SetTimeInMicroseconds( UInt64 time );

    void AdvanceMicroseconds( UInt64 delta );

    void AdvanceMilliseconds( UInt32 delta );

    private:

    UInt64 m_time;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTMANUALCLOCK_H ? */
