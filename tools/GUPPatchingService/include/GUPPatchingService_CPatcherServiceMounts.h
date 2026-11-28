/*
 *  GUPPatchingService: headless updater of the products of a machine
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

#ifndef GUPPATCHINGSERVICE_CPATCHERSERVICEMOUNTS_H
#define GUPPATCHINGSERVICE_CPATCHERSERVICEMOUNTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#include "gucefPRODMAN_CUpdateServiceMounts.h"
#define GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The mounts of the service with what the archive type "patcher" of vfspluginPATCHER, which the tool links, adds to
 *  the generic ones of gucefPRODMAN:
 *  - a mount that is refused gets the reason of the release view (CPatcherViewLoadResult: a signature of an
 *    untrusted key, a pointer that cannot be fetched, a rollback, ...). The VFS does not hand that reason back, so
 *    the release is loaded once more in an archive of its own that is not mounted, only to read why;
 *  - a mounted repository is refreshed with CPatcherViewArchive::Refresh(), which switches the view to a newer
 *    release of its channel without unmounting it.
 *  Repositories of other types get the generic behaviour.
 */
class CPatcherServiceMounts : public PRODMAN::CUpdateServiceMounts
{
    public:

    explicit CPatcherServiceMounts( VFS::CVFS& vfs );

    virtual ~CPatcherServiceMounts();

    protected:

    virtual bool MountRepositoryArchive( const PRODMAN::CUpdateRepositorySettings& repository, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;

    virtual TRefreshOutcome RefreshRepositoryArchive( const PRODMAN::CUpdateRepositorySettings& repository, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPatcherServiceMounts( const CPatcherServiceMounts& src );              /**< not implemented */
    CPatcherServiceMounts& operator=( const CPatcherServiceMounts& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_CPATCHERSERVICEMOUNTS_H ? */
