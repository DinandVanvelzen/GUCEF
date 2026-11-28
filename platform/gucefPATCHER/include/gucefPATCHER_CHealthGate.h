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


#ifndef GUCEF_PATCHER_CHEALTHGATE_H
#define GUCEF_PATCHER_CHEALTHGATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#include "gucefPATCHER_IUpdateHealthProbe.h"
#define GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#endif /* GUCEF_PATCHER_IUPDATEHEALTHPROBE_H ? */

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
 *  Decides whether an applied update is kept (design section 10), as a state machine that the caller drives by calling
 *  Evaluate() repeatedly, from its pulse or a timer. It does not sleep and starts no threads; the time comes from the
 *  clock that is passed in, so a test runs any timeline at once.
 *
 *  - KEEP once the probe has said HEALTHY without a break for the settle time (a settle time of 0: the first HEALTHY).
 *  - ROLLBACK as soon as the probe says UNHEALTHY, or when the timeout passes, counted from the first evaluation,
 *    without a KEEP. A timeout of 0 is no time limit.
 *  - WAIT otherwise. A PENDING breaks the healthy stretch: the settle time starts again at the next HEALTHY.
 *
 *  A decision stands: once KEEP or ROLLBACK, Evaluate() answers it without asking the probe, until Reset().
 */
class GUCEF_PATCHER_EXPORT_CPP CHealthGate
{
    public:

    enum TDecision
    {
        DECISION_WAIT = 0       ,
        DECISION_KEEP           ,
        DECISION_ROLLBACK
    };

    CHealthGate( void );

    virtual ~CHealthGate();

    /**
     *  One step of the evaluation
     *
     *  @param probe        the health condition
     *  @param settleMs     how long the probe has to say HEALTHY without a break
     *  @param timeoutMs    the longest the evaluation may take from its first step; 0 is no limit
     *  @param nowProvider  the clock of the evaluation
     */
    TDecision Evaluate( IUpdateHealthProbe& probe                   ,
                        UInt64 settleMs                             ,
                        UInt64 timeoutMs                            ,
                        const CORE::CIMonotonicClock& nowProvider   );

    /** Starts a new evaluation */
    void Reset( void );

    TDecision GetDecision( void ) const;

    bool IsDecided( void ) const;

    /** Why: the detail of the probe, or the timeout */
    const CORE::CString& GetDetail( void ) const;

    IUpdateHealthProbe::THealth GetLastHealth( void ) const;

    /** How long the evaluation has taken until its latest step */
    UInt64 GetElapsedMs( void ) const;

    static const char* DecisionToString( TDecision decision );

    private:

    bool m_started;
    UInt64 m_startMs;
    UInt64 m_lastMs;
    bool m_inHealthyStretch;
    UInt64 m_healthySinceMs;
    TDecision m_decision;
    IUpdateHealthProbe::THealth m_lastHealth;
    CORE::CString m_detail;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CHEALTHGATE_H ? */
