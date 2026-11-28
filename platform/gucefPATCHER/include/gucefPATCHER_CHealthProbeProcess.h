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


#ifndef GUCEF_PATCHER_CHEALTHPROBEPROCESS_H
#define GUCEF_PATCHER_CHEALTHPROBEPROCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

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
 *  Healthy when a process of the install, one whose executable image is anywhere below the directory of the install,
 *  has been seen running without a break for at least the given time (CORE::FindProcessesByImagePath with
 *  PROCESSIMAGEMATCH_UNDER_DIRECTORY). A process that was seen and is gone at a later check is a crash: UNHEALTHY,
 *  so a crash loop never settles. Nothing seen yet, or not long enough yet, is PENDING.
 *
 *  The probe sees what each Check() sees: how long a process has run is counted from the first check that saw it, with
 *  the time the caller passes. The directory is a path of the file system of this machine (a process image has no
 *  VFS path): VFS::CVFS::GetActualFilePath() gives it for a file of a mounted install. A caller whose own executable
 *  is in the install excludes its own process (SetExcludedProcessId()).
 */
class GUCEF_PATCHER_EXPORT_CPP CHealthProbeProcess : public IUpdateHealthProbe
{
    public:

    /**
     *  @param installDirectory     a file system path: processes whose image is below it are those of the install
     *  @param minimumRunningMs     how long one of them has to be seen running without a break
     */
    CHealthProbeProcess( const CORE::CString& installDirectory, UInt64 minimumRunningMs );

    virtual ~CHealthProbeProcess() GUCEF_VIRTUAL_OVERRIDE;

    virtual THealth Check( UInt64 nowMs, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;

    /** Forgets the processes seen so far */
    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** A process that does not count, such as the one of the caller; 0 for none */
    void SetExcludedProcessId( CORE::TProcessId pid );

    const CORE::CString& GetInstallDirectory( void ) const;

    UInt64 GetMinimumRunningMs( void ) const;

    private:

    typedef GUCEF::map< CORE::TProcessId, UInt64 > TFirstSeenMap;

    CORE::CString m_installDirectory;
    UInt64 m_minimumRunningMs;
    CORE::TProcessId m_excludedPid;
    TFirstSeenMap m_firstSeen;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CHEALTHPROBEPROCESS_H ? */
