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

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHRESULT_H
#define GUCEF_PATCHER_CRELEASEPUBLISHRESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CSOURCETREEWALKER_H
#include "gucefPATCHER_CSourceTreeWalker.h"
#define GUCEF_PATCHER_CSOURCETREEWALKER_H
#endif /* GUCEF_PATCHER_CSOURCETREEWALKER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H
#include "gucefPATCHER_CReleasePublishProgress.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H ? */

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
 *  The outcome of a publish of CReleasePublisher: whether the pointer now names the new release, why not when it does
 *  not, what was written (the names and the bytes of the manifest) and the counters of the work. A publish that fails
 *  or is cancelled never changes the pointer; blobs it completed stay, they are named by their content and are pruned
 *  when no manifest refers to them.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleasePublishResult
{
    public:

    bool success;
    bool cancelled;
    CORE::CString::StringVector errors;         /**< what made the publish fail, the first one first */
    CORE::CString::StringVector warnings;       /**< what was skipped or changed without failing it */
    CSourceTreeWalker::TSkippedVector skipped;  /**< the entries of the source that are not in the release, with the reason; the reserved directory is not listed */
    UInt32 linkedFiles;                         /**< files that are links to files: published as copies of their target */
    UInt32 linkedDirectories;                   /**< links to directories that were followed: published as copies of the tree */
    UInt32 packsWithDeltas;                     /**< packs whose release carries links of a delta chain */
    UInt32 packDeltasMade;                      /**< deltas made for this release (the others of a chain are carried over from the previous release) */
    UInt64 packDeltaBytes;                      /**< the stored bytes of the deltas that were made */

    UInt64 sequence;                            /**< of the release that was published */
    UInt64 previousSequence;                    /**< of the pointer before the publish, 0 when there was none */
    CORE::CString manifestName;                 /**< <sequence>-<sha256>.json */
    CORE::CString manifestPath;                 /**< VFS path in the repository */
    CORE::CString manifestSha256;
    CORE::CString pointerPath;                  /**< VFS path in the repository */
    CORE::CDynamicBuffer manifestBytes;         /**< as published and signed */
    CORE::CDynamicBuffer pointerBytes;          /**< as published and signed */
    CReleaseManifest manifest;
    CReleasePublishProgress::SCounters counters;

    CReleasePublishResult( void );

    void Clear( void );

    /** The first error, empty when there is none */
    CORE::CString GetFirstError( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEPUBLISHRESULT_H ? */
