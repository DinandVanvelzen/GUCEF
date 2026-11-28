/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefPRODMAN_CInstallUpdateLock.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CInstallUpdateLock::LockFileName = ".update.lock";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInstallUpdateLock::CInstallUpdateLock( void )
    : m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallUpdateLock::~CInstallUpdateLock()
{GUCEF_TRACE;

    m_lock.Release();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CInstallUpdateLock::GetLockFilePath( const CORE::CString& installDirectory )
{GUCEF_TRACE;

    return CORE::CombinePath( installDirectory, LockFileName );
}

/*-------------------------------------------------------------------------*/

CInstallUpdateLock::TOutcome
CInstallUpdateLock::TryAcquire( const CORE::CString& lockFilePath, UInt32 waitMs )
{GUCEF_TRACE;

    // the file lock treats a time of 0 as no limit: one millisecond is one try
    switch ( m_lock.Acquire( lockFilePath, true, 0 == waitMs ? 1 : waitMs ) )
    {
        case AUTH::CFileLock::LOCKOUTCOME_TAKEN: return OUTCOME_TAKEN;
        case AUTH::CFileLock::LOCKOUTCOME_TIMED_OUT: return OUTCOME_BUSY;
        default: return OUTCOME_UNAVAILABLE;
    }
}

/*-------------------------------------------------------------------------*/

void
CInstallUpdateLock::Release( void )
{GUCEF_TRACE;

    m_lock.Release();
}

/*-------------------------------------------------------------------------*/

bool
CInstallUpdateLock::IsHeld( void ) const
{GUCEF_TRACE;

    return m_lock.IsHeld();
}

/*-------------------------------------------------------------------------*/

bool
CInstallUpdateLock::IsSupported( void )
{GUCEF_TRACE;

    return AUTH::CFileLock::IsSupported();
}

/*-------------------------------------------------------------------------*/

const char*
CInstallUpdateLock::OutcomeToString( TOutcome outcome )
{GUCEF_TRACE;

    switch ( outcome )
    {
        case OUTCOME_TAKEN: return "taken";
        case OUTCOME_BUSY: return "busy";
        case OUTCOME_UNAVAILABLE: return "unavailable";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
