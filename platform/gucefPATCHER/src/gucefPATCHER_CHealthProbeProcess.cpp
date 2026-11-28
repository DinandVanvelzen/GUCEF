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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CHealthProbeProcess.h"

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

CHealthProbeProcess::CHealthProbeProcess( const CORE::CString& installDirectory, UInt64 minimumRunningMs )
    : IUpdateHealthProbe()
    , m_installDirectory( installDirectory )
    , m_minimumRunningMs( minimumRunningMs )
    , m_excludedPid( 0 )
    , m_firstSeen()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHealthProbeProcess::~CHealthProbeProcess()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

IUpdateHealthProbe::THealth
CHealthProbeProcess::Check( UInt64 nowMs, CORE::CString& detail )
{GUCEF_TRACE;

    CORE::TProcessIdVector pids;
    if ( !CORE::FindProcessesByImagePath( m_installDirectory, CORE::PROCESSIMAGEMATCH_UNDER_DIRECTORY, pids ) )
    {
        detail = "the processes of the system cannot be listed";
        return HEALTH_PENDING;
    }

    GUCEF::set< CORE::TProcessId > running;
    for ( CORE::TProcessIdVector::const_iterator i = pids.begin(); i != pids.end(); ++i )
    {
        if ( 0 != (*i) && m_excludedPid != (*i) )
            running.insert( (*i) );
    }

    // a process seen before that is gone now ended: a crash, however long it ran
    for ( TFirstSeenMap::const_iterator i = m_firstSeen.begin(); i != m_firstSeen.end(); ++i )
    {
        if ( running.find( (*i).first ) == running.end() )
        {
            detail = "the process " + CORE::ToString( (UInt64) (*i).first ) + " of the install ended after " +
                     CORE::ToString( nowMs >= (*i).second ? nowMs - (*i).second : 0 ) + " ms";
            return HEALTH_UNHEALTHY;
        }
    }

    UInt64 longestMs = 0;
    CORE::TProcessId longestPid = 0;
    for ( GUCEF::set< CORE::TProcessId >::const_iterator i = running.begin(); i != running.end(); ++i )
    {
        TFirstSeenMap::iterator n = m_firstSeen.find( (*i) );
        if ( n == m_firstSeen.end() )
            n = m_firstSeen.insert( TFirstSeenMap::value_type( (*i), nowMs ) ).first;
        const UInt64 runningMs = nowMs >= (*n).second ? nowMs - (*n).second : 0;
        if ( 0 == longestPid || runningMs > longestMs )
        {
            longestMs = runningMs;
            longestPid = (*i);
        }
    }

    if ( 0 == longestPid )
    {
        detail = "no process of the install is running";
        return HEALTH_PENDING;
    }
    if ( longestMs >= m_minimumRunningMs )
    {
        detail = "the process " + CORE::ToString( (UInt64) longestPid ) + " of the install runs for " + CORE::ToString( longestMs ) + " ms";
        return HEALTH_HEALTHY;
    }
    detail = "the process " + CORE::ToString( (UInt64) longestPid ) + " of the install runs for " + CORE::ToString( longestMs ) +
             " ms of the " + CORE::ToString( m_minimumRunningMs ) + " ms it needs";
    return HEALTH_PENDING;
}

/*-------------------------------------------------------------------------*/

void
CHealthProbeProcess::Reset( void )
{GUCEF_TRACE;

    m_firstSeen.clear();
}

/*-------------------------------------------------------------------------*/

void
CHealthProbeProcess::SetExcludedProcessId( CORE::TProcessId pid )
{GUCEF_TRACE;

    m_excludedPid = pid;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHealthProbeProcess::GetInstallDirectory( void ) const
{GUCEF_TRACE;

    return m_installDirectory;
}

/*-------------------------------------------------------------------------*/

UInt64
CHealthProbeProcess::GetMinimumRunningMs( void ) const
{GUCEF_TRACE;

    return m_minimumRunningMs;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
