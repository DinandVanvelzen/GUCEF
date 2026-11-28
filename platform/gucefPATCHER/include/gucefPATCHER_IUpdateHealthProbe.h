/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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


#ifndef GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#define GUCEF_PATCHER_IUPDATEHEALTHPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The health condition of an applied update (design section 10): one look at whether the updated product works.
 *  CHealthGate asks it repeatedly and decides from the answers and the time whether the update is kept or rolled back.
 *
 *  A probe answers at once: it starts no threads and does not wait. Time is given to it (the monotonic time of the
 *  caller's clock in milliseconds), so a probe that needs it, for how long something has been seen, uses that and no
 *  clock of its own. HEALTHY says the product works now, UNHEALTHY that it has failed (a crash: no waiting helps),
 *  PENDING that it cannot tell yet (not started, not long enough). The detail says why, for the log and the user.
 *
 *  The built-in probes are CHealthProbeAlways, CHealthProbeFile and CHealthProbeProcess; a coordinator or service adds
 *  its own (an HTTP endpoint, a report of the product) by implementing this interface.
 */
class GUCEF_PATCHER_EXPORT_CPP IUpdateHealthProbe
{
    public:

    enum THealth
    {
        HEALTH_HEALTHY = 0      ,
        HEALTH_UNHEALTHY        ,
        HEALTH_PENDING
    };

    IUpdateHealthProbe( void );

    virtual ~IUpdateHealthProbe();

    /**
     *  One look at the health
     *
     *  @param nowMs    the monotonic time of the caller in milliseconds
     *  @param detail   why: a short text
     */
    virtual THealth Check( UInt64 nowMs, CORE::CString& detail ) = 0;

    /** Forgets what earlier checks saw, for a new evaluation. Nothing by default */
    virtual void Reset( void );

    static const char* HealthToString( THealth health );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_IUPDATEHEALTHPROBE_H ? */
