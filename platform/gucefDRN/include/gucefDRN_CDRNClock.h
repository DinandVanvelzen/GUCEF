/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNCLOCK_H
#define GUCEF_DRN_CDRNCLOCK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The time base of DRN: a monotonic clock in microseconds.
 *  The node clock of every node in the process is this clock. Link clocks count from a link epoch on it.
 */
class GUCEF_DRN_EXPORT_CPP CDRNClock
{
    public:

    /** Monotonic microseconds since a process wide origin */
    static UInt64 NowInMicroseconds( void );

    /** Monotonic milliseconds since the same origin */
    static UInt64 NowInMilliseconds( void );

    /** Gives a time in microseconds that never goes back */
    typedef UInt64 (*TTimeSource)( void );

    /**
     *  For tests that run links or nodes in a time of their own: every clock of the module follows the source
     *  @param source GUCEF_NULL = the clock of the machine. Set only while no thread uses the module
     */
    static void SetTimeSource( TTimeSource source );

    private:

    CDRNClock( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNCLOCK_H ? */
