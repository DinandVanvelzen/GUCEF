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

#ifndef GUCEF_PATCHER_CREPOSITORYPRUNER_H
#define GUCEF_PATCHER_CREPOSITORYPRUNER_H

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
namespace VFS { class CVFS; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Removes old releases from a repository: per product and channel the newest releases (by sequence) are kept, and
 *  every manifest a pointer names; the other manifests go with their signatures. Then every blob and leaf hash file
 *  that no kept manifest of any product refers to goes, and temporary files of unfinished writes. A file younger than
 *  the minimum age is never removed, so a publish that runs while the repository is pruned keeps the blobs it wrote
 *  before its manifest. A kept manifest that cannot be read stops the removal of blobs: what it refers to is unknown.
 *  The dry run reports what would be removed and removes nothing. Signatures are not checked: run the verifier for that.
 */
class GUCEF_PATCHER_EXPORT_CPP CRepositoryPruner
{
    public:

    struct GUCEF_PATCHER_EXPORT_CPP SSettings
    {
        UInt32 keepReleasesPerChannel;      /**< at least 1 */
        bool dryRun;
        UInt64 minimumAgeInSeconds;         /**< files younger than this stay; default an hour */
        CORE::CString documentCodec;        /**< "json" */

        SSettings( void );
    };

    struct GUCEF_PATCHER_EXPORT_CPP SReport
    {
        CORE::CString::StringVector removedManifests;     /**< paths of the repository; with dryRun: would be removed */
        CORE::CString::StringVector removedFiles;         /**< blobs, leaf hash files, temporary files and signatures */
        UInt32 keptManifests;
        UInt32 keptBlobs;
        UInt32 tooYoung;                                    /**< files that would go but are younger than the minimum age */
        UInt64 bytesFreed;
        CORE::CString::StringVector errors;
        CORE::CString::StringVector warnings;

        SReport( void );
        void Clear( void );
        bool IsOk( void ) const;
    };

    /** True when everything that was to go is gone (or, dry run, could be determined) */
    static bool Prune( VFS::CVFS& vfs                         ,
                       const CORE::CString& repositoryVfsPath ,
                       const SSettings& settings              ,
                       SReport& report                        );

    private:

    CRepositoryPruner( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CREPOSITORYPRUNER_H ? */
