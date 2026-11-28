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


#ifndef GUCEF_PATCHER_CHEALTHPROBEFILE_H
#define GUCEF_PATCHER_CHEALTHPROBEFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Healthy when a file at a VFS path exists and was modified after a given time: a product that writes a health
 *  file once it works (as the new GUPPatchingService does). PENDING while the file is not there or older; a missing
 *  file never becomes UNHEALTHY by itself, the timeout of the gate decides that.
 */
class GUCEF_PATCHER_EXPORT_CPP CHealthProbeFile : public IUpdateHealthProbe
{
    public:

    /**
     *  @param vfsPath          the health file
     *  @param notAfterUtcMs    the file must be modified later than this, in milliseconds since 1970-01-01 UTC
     */
    CHealthProbeFile( const CORE::CString& vfsPath, UInt64 notAfterUtcMs );

    virtual ~CHealthProbeFile() GUCEF_VIRTUAL_OVERRIDE;

    virtual THealth Check( UInt64 nowMs, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;

    const CORE::CString& GetPath( void ) const;

    UInt64 GetNotAfterUtcMs( void ) const;

    private:

    CORE::CString m_vfsPath;
    UInt64 m_notAfterUtcMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CHEALTHPROBEFILE_H ? */
