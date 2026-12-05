/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
 *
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

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANSETTINGS_H
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLICENCE_H
#include "gucefASSETSTORE_CAssetLicence.h"
#define GUCEF_ASSETSTORE_CASSETLICENCE_H
#endif /* GUCEF_ASSETSTORE_CASSETLICENCE_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The settings of the storage scan (CAssetStorageScan), the section "scan" of the settings of the service:
 *
 *  - "settleSeconds": a pack with a file that was modified within this time is left for the next run (content that is
 *    still being copied), default 60; 0 takes every pack as it is.
 *  - "schedule": when the service runs a scan by itself, a cron expression in UTC, default "0 * * * *" (hourly);
 *    empty: no schedule.
 *  - "atStart": a scan shortly after the service starts, default on.
 *  - "vendorLicences": the licence of the content of a vendor folder that has no licence file of its own: entries
 *    "vendor=class" or "vendor=class:restriction,restriction", separated by ';'. In the settings file also an object
 *    with a member per vendor folder, its value the class or { "class": "...", "restrictions": [ ] }.
 *  - "lockWaitMs": how long one wait of the scan for a lock of the catalogue lasts before the attempt of the scan is given
 *    up, default 60000. A lock that another thread holds for longer (a stalled main thread, a long write) is no failure
 *    of the job: the scan runs again after a pause, see "lockRetries".
 *  - "lockRetries": how many times a scan job runs again after a lock stayed busy for longer than its wait, default 5;
 *    after that the job fails and says so, the next scan of the schedule goes over the storage again.
 *  - "lockRetryDelayMs": the pause before the first run again, doubled for each next one up to 60000, default 2000.
 *
 *  The three lock settings serve the other work that a busy lock delays too (CAssetLockRetry): the jobs "index-pack",
 *  the jobs of the converter that may run again (convert_pack, cook_pack, validate_pack, convert_file with a jobKey), and
 *  the writes of a conversion or reprocessing (its commit, the load of the pack index after it, the audit entry).
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetStorageScanSettings : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::map< CORE::CString, CAssetLicence > TVendorLicenceMap;

    static const CORE::CString DefaultSchedule;         /**< "0 * * * *" */

    UInt32 settleSeconds;
    CORE::CString schedule;
    bool atStart;
    CORE::CString vendorLicences;
    UInt32 lockWaitMs;
    UInt32 lockRetries;
    UInt32 lockRetryDelayMs;

    CAssetStorageScanSettings( void );
    virtual ~CAssetStorageScanSettings() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The entries of a vendorLicences text by the vendor folder in lower case. False with the reason for the first entry
     *  that cannot be read; the entries that can be read are in the map all the same
     */
    static bool ParseVendorLicences( const CORE::CString& text, TVendorLicenceMap& entries, CORE::CString& problem );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANSETTINGS_H ? */
