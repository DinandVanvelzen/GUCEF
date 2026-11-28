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

#ifndef GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H
#define GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSCANNER_H
#include "gucefPATCHER_CInstallScanner.h"
#define GUCEF_PATCHER_CINSTALLSCANNER_H
#endif /* GUCEF_PATCHER_CINSTALLSCANNER_H ? */

#ifndef GUCEF_PATCHER_CTRANSFERSTAGE_H
#include "gucefPATCHER_CTransferStage.h"
#define GUCEF_PATCHER_CTRANSFERSTAGE_H
#endif /* GUCEF_PATCHER_CTRANSFERSTAGE_H ? */

#ifndef GUCEF_PATCHER_CRELEASECOMPONENT_H
#include "gucefPATCHER_CReleaseComponent.h"
#define GUCEF_PATCHER_CRELEASECOMPONENT_H
#endif /* GUCEF_PATCHER_CRELEASECOMPONENT_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTASETTINGS_H
#include "gucefPATCHER_CPackDeltaSettings.h"
#define GUCEF_PATCHER_CPACKDELTASETTINGS_H
#endif /* GUCEF_PATCHER_CPACKDELTASETTINGS_H ? */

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
 *  The settings of CProductUpdater (design section 11): what is updated where from which sources, how the work is
 *  spread over the pools, the limits of the transfer, how the update is applied and how long the health gate waits.
 *  The configuration names are those of the members; the sources are a list of values "sources", the retry policy
 *  the attributes retryMaxAttempts, retryBackoffInitialMs, retryBackoffMaxMs and retryJitterPercent, the deselected
 *  components a list "deselectedOptionalComponents". A value that is not in the configuration keeps its default.
 *
 *  Plain data, no locks: the updater takes a copy when a job starts.
 */
class GUCEF_PATCHER_EXPORT_CPP CProductUpdaterSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString DefaultJobThreadPoolName;    /**< "patcher.job" */
    static const CORE::CString DefaultDocumentCodec;        /**< "json" */

    CORE::CString product;                          /**< the product of the install; empty: the product of the release the sources hold */
    CORE::CString channel;                          /**< the channel; empty: the channel of the release the sources hold */
    CORE::CString installRoot;                      /**< the VFS path of the install, in a writeable mount */
    CORE::CString::StringVector sources;            /**< VFS path prefixes of release views, in order of preference */
    CApplyJournal::TMode applyMode;                 /**< in place (default) or side by side */
    UInt32 keepVersions;                            /**< backups (in place) or previous versions (side by side) kept; default 3 */

    CORE::CString cpuThreadPoolName;                /**< hashing: "patcher.cpu" */
    UInt32 cpuThreads;                              /**< 0: the pool as it is, a new pool gets the logical cores */
    CORE::CString ioThreadPoolName;                 /**< copies and verification: "patcher.io" */
    UInt32 ioThreads;                               /**< 0: the pool as it is, a new pool gets maxParallelFiles */
    CORE::CString jobThreadPoolName;                /**< the thread of the async forms: "patcher.job" */
    UInt32 maxParallelHashes;                       /**< files hashed at once by a scan; default 64 */
    UInt32 maxParallelFiles;                        /**< files transferred at once; default 4 */
    UInt32 chunkSize;                               /**< bytes read at once per file; default 1 MiB */
    UInt64 bandwidthLimitBytesPerSecond;            /**< over all reads from sources; 0 is unlimited */
    CORE::CJobRetryPolicy retryPolicy;              /**< rounds over the sources per file; default 3 with 250 ms doubling to 10 s, 20 % jitter */
    UInt64 sourceDemotionMs;                        /**< how long a source that served bad data is tried last; default 5 minutes */
    UInt64 freeSpaceMarginBytes;                    /**< what stays free on the volume besides the stage; default 64 MiB */
    bool checkFreeSpace;                            /**< default true */

    UInt64 healthSettleMs;                          /**< how long the probe must say healthy without a break; default 0 */
    UInt64 healthTimeoutMs;                         /**< how long the health gate waits for a decision; 0 is no limit; default 60 s */
    UInt32 healthPollIntervalMs;                    /**< between two looks of the health gate; default 100 */
    bool manualHealthDecision;                      /**< Apply() leaves the decision to the caller: Commit() or Rollback(); default false */

    bool protectStoreOwnedComponents;               /**< a store-managed install: store-owned components are never touched; default false */
    bool excludeStoreOwnedComponents;               /**< the install root is a content root next to a store-managed install: the components the manifest marks as store-owned are no part of this install (not planned, not protected, not recorded); default false */
    CORE::CString::StringSet excludedComponents;    /**< further components, by their names in the manifests, that are no part of this install in the same way (the components a store reports as its own) */
    bool caseInsensitiveTarget;                     /**< the install is on a case insensitive file system; default false */
    CORE::CString::StringSet deselectedOptionalComponents;  /**< optional components that are not installed */
    CPackDeltaSettings packDelta;                   /**< whether and how packs are updated by deltas (notes of the delta packs, section 12.9); the child "packDelta" of the configuration */

    CORE::CString documentCodec;                    /**< of the release documents of the sources and of the state: "json" */
    UInt32 progressIntervalMs;                      /**< the shortest time between two UpdateProgress events; default 250 */

    CProductUpdaterSettings( void );
    CProductUpdaterSettings( const CProductUpdaterSettings& src );
    virtual ~CProductUpdaterSettings();
    CProductUpdaterSettings& operator=( const CProductUpdaterSettings& src );

    /** Whether the component is no part of this install: excluded by name or as store-owned, or optional and deselected */
    bool IsComponentLeftOut( const CReleaseComponent& component ) const;

    /** The scanner settings these settings give */
    CInstallScanner::SSettings GetScannerSettings( bool verifyMode ) const;

    /** The transfer settings these settings give */
    CTransferStage::SSettings GetTransferSettings( void ) const;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False for an apply mode that is not known; the other values keep what they had when they are absent */
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H ? */
