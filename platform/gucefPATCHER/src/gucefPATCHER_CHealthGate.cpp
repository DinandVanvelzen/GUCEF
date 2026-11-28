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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CHealthGate.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHealthGate::CHealthGate( void )
    : m_started( false )
    , m_startMs( 0 )
    , m_lastMs( 0 )
    , m_inHealthyStretch( false )
    , m_healthySinceMs( 0 )
    , m_decision( DECISION_WAIT )
    , m_lastHealth( IUpdateHealthProbe::HEALTH_PENDING )
    , m_detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHealthGate::~CHealthGate()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHealthGate::TDecision
CHealthGate::Evaluate( IUpdateHealthProbe& probe                 ,
                       UInt64 settleMs                           ,
                       UInt64 timeoutMs                          ,
                       const CORE::CIMonotonicClock& nowProvider )
{GUCEF_TRACE;

    if ( DECISION_WAIT != m_decision )
        return m_decision;

    const UInt64 nowMs = nowProvider.GetMonotonicTimeInMs();
    if ( !m_started )
    {
        m_started = true;
        m_startMs = nowMs;
    }
    m_lastMs = nowMs;
    const UInt64 elapsedMs = nowMs >= m_startMs ? nowMs - m_startMs : 0;

    CORE::CString detail;
    m_lastHealth = probe.Check( nowMs, detail );
    m_detail = detail;
    switch ( m_lastHealth )
    {
        case IUpdateHealthProbe::HEALTH_UNHEALTHY:
        {
            m_decision = DECISION_ROLLBACK;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HealthGate: Unhealthy after " << elapsedMs << " ms: " << m_detail );
            return m_decision;
        }
        case IUpdateHealthProbe::HEALTH_HEALTHY:
        {
            if ( !m_inHealthyStretch )
            {
                m_inHealthyStretch = true;
                m_healthySinceMs = nowMs;
            }
            const UInt64 healthyMs = nowMs >= m_healthySinceMs ? nowMs - m_healthySinceMs : 0;
            if ( healthyMs >= settleMs )
            {
                m_decision = DECISION_KEEP;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HealthGate: Healthy for " << healthyMs << " ms after " << elapsedMs << " ms: " << m_detail );
                return m_decision;
            }
            break;
        }
        case IUpdateHealthProbe::HEALTH_PENDING:
        default:
        {
            m_inHealthyStretch = false;
            break;
        }
    }

    if ( 0 != timeoutMs && elapsedMs >= timeoutMs )
    {
        m_decision = DECISION_ROLLBACK;
        m_detail = "no healthy state within " + CORE::ToString( timeoutMs ) + " ms, the latest: " + detail;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HealthGate: " << m_detail );
    }
    return m_decision;
}

/*-------------------------------------------------------------------------*/

void
CHealthGate::Reset( void )
{GUCEF_TRACE;

    m_started = false;
    m_startMs = 0;
    m_lastMs = 0;
    m_inHealthyStretch = false;
    m_healthySinceMs = 0;
    m_decision = DECISION_WAIT;
    m_lastHealth = IUpdateHealthProbe::HEALTH_PENDING;
    m_detail.Clear();
}

/*-------------------------------------------------------------------------*/

CHealthGate::TDecision
CHealthGate::GetDecision( void ) const
{GUCEF_TRACE;

    return m_decision;
}

/*-------------------------------------------------------------------------*/

bool
CHealthGate::IsDecided( void ) const
{GUCEF_TRACE;

    return DECISION_WAIT != m_decision;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHealthGate::GetDetail( void ) const
{GUCEF_TRACE;

    return m_detail;
}

/*-------------------------------------------------------------------------*/

IUpdateHealthProbe::THealth
CHealthGate::GetLastHealth( void ) const
{GUCEF_TRACE;

    return m_lastHealth;
}

/*-------------------------------------------------------------------------*/

UInt64
CHealthGate::GetElapsedMs( void ) const
{GUCEF_TRACE;

    return m_started && m_lastMs >= m_startMs ? m_lastMs - m_startMs : 0;
}

/*-------------------------------------------------------------------------*/

const char*
CHealthGate::DecisionToString( TDecision decision )
{GUCEF_TRACE;

    switch ( decision )
    {
        case DECISION_WAIT:     return "wait";
        case DECISION_KEEP:     return "keep";
        case DECISION_ROLLBACK: return "rollback";
        default:                return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
