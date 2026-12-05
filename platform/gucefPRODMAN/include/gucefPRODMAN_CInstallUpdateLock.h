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

#ifndef GUCEF_PRODMAN_CINSTALLUPDATELOCK_H
#define GUCEF_PRODMAN_CINSTALLUPDATELOCK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_AUTH_CFILELOCK_H
#include "gucefAUTH_CFileLock.h"
#define GUCEF_AUTH_CFILELOCK_H
#endif /* GUCEF_AUTH_CFILELOCK_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The lock of an install that more than one updater can change: the update service and the install script of a
 *  package (a package upgrade runs "install.sh --upgrade"). Whoever changes the active release of the install holds
 *  the lock while it does: the service for the length of an apply (stop, switch, start, health), the script for the
 *  length of its install. The other waits or refuses with a clear message, so the two never change the install at
 *  the same time and neither works on what the other is half way through.
 *
 *  The lock is an advisory lock on the file ".update.lock" in the install directory, the directory that holds
 *  "current": flock() on POSIX systems (what flock(1) takes in a shell script: "flock -w 600 9" with the file as
 *  descriptor 9), LockFileEx() on Windows (AUTH::CFileLock). The kernel lets go of it when the holder ends, so a holder
 *  that crashed leaves no stale lock. The file is made when it is not there and never deleted.
 *
 *  The lock covers what changes the active release, not the preparation: staging a release beside "current" is
 *  harmless to a script that swaps "current" and is checked again by the apply (the install is looked at again before
 *  the switch).
 *
 *  An object holds at most one lock; taking another lets go of the first.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CInstallUpdateLock
{
    public:

    static const CORE::CString LockFileName;        /**< ".update.lock" */

    enum EOutcome
    {
        OUTCOME_TAKEN = 0   ,
        OUTCOME_BUSY        ,   /**< another updater holds it for longer than the time given */
        OUTCOME_UNAVAILABLE     /**< the lock file cannot be opened or made, or the platform has no file locks */
    };
    typedef enum EOutcome TOutcome;

    CInstallUpdateLock( void );

    /** Lets go of the lock */
    ~CInstallUpdateLock();

    /** The path of the lock file of the install directory (a path of the file system) */
    static CORE::CString GetLockFilePath( const CORE::CString& installDirectory );

    /** Takes the lock on the file, waiting up to the time given (milliseconds; 0 tries once) */
    TOutcome TryAcquire( const CORE::CString& lockFilePath, UInt32 waitMs = 0 );

    void Release( void );

    bool IsHeld( void ) const;

    /** Whether the platform has file locks at all */
    static bool IsSupported( void );

    static const char* OutcomeToString( TOutcome outcome );

    private:

    CInstallUpdateLock( const CInstallUpdateLock& src );
    CInstallUpdateLock& operator=( const CInstallUpdateLock& src );

    AUTH::CFileLock m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CINSTALLUPDATELOCK_H ? */
