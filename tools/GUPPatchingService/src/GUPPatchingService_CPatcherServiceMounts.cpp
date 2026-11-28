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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H
#include "vfspluginPATCHER_CPatcherViewArchive.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H ? */

#include "GUPPatchingService_CPatcherServiceMounts.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef VFSPLUGIN::PATCHERVIEW::CPatcherViewArchive TPatcherArchive;
typedef VFSPLUGIN::PATCHERVIEW::CPatcherViewSettings TPatcherSettings;
typedef VFSPLUGIN::PATCHERVIEW::CPatcherViewLoadResult TPatcherLoadResult;

/*-------------------------------------------------------------------------*/

CPatcherServiceMounts::CPatcherServiceMounts( VFS::CVFS& vfs )
    : PRODMAN::CUpdateServiceMounts( vfs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherServiceMounts::~CPatcherServiceMounts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPatcherServiceMounts::MountRepositoryArchive( const PRODMAN::CUpdateRepositorySettings& repository, CORE::CString& error )
{GUCEF_TRACE;

    if ( PRODMAN::CUpdateServiceMounts::MountRepositoryArchive( repository, error ) )
        return true;
    if ( repository.type != TPatcherArchive::ArchiveTypeName )
        return false;

    // the VFS keeps the reason of the refusal to itself: the release is loaded once more, unmounted, to learn it
    const VFS::CArchiveSettings archiveSettings = repository.GetArchiveSettings();
    TPatcherSettings viewSettings;
    viewSettings.LoadFromValueList( archiveSettings.GetArchiveSpecificSettings() );
    TPatcherArchive probe;
    if ( probe.LoadArchive( viewSettings, repository.GetArchiveName() + "-diagnosis" ) )
    {
        // it loads now: whatever stopped the mount has passed, the next attempt will tell
        probe.UnloadArchive();
        error = "the repository \"" + repository.id + "\" (" + repository.GetSourceUri() + ") could not be mounted, but loads now";
        return false;
    }
    const TPatcherLoadResult result = probe.GetLastLoadResult();
    error = "the repository \"" + repository.id + "\" (" + repository.GetSourceUri() + ") cannot be mounted: " + result.ToString();
    return false;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CUpdateServiceMounts::TRefreshOutcome
CPatcherServiceMounts::RefreshRepositoryArchive( const PRODMAN::CUpdateRepositorySettings& repository, CORE::CString& detail )
{GUCEF_TRACE;

    VFS::CVFS::TArchivePtr archive = GetVfs().GetMountedArchive( repository.GetArchiveName() );
    if ( archive.IsNULL() )
    {
        detail = "the mount \"" + repository.GetArchiveName() + "\" is not in the VFS";
        return REFRESH_LOST;
    }
    if ( archive->GetType() != TPatcherArchive::ArchiveTypeName )
        return PRODMAN::CUpdateServiceMounts::RefreshRepositoryArchive( repository, detail );

    // the type names the class: the archive of the type "patcher" is the release view of the plugin
    TPatcherArchive* view = static_cast< TPatcherArchive* >( archive.GetPointerAlways() );
    TPatcherLoadResult result;
    const TPatcherArchive::TRefreshOutcome outcome = view->Refresh( &result );
    detail = result.ToString();
    switch ( outcome )
    {
        case TPatcherArchive::REFRESH_UNCHANGED: return REFRESH_UNCHANGED;
        case TPatcherArchive::REFRESH_SWITCHED: return REFRESH_SWITCHED;
        case TPatcherArchive::REFRESH_REFUSED:
        case TPatcherArchive::REFRESH_FAILED:
        default: return REFRESH_FAILED;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
