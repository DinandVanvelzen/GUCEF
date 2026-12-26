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

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H
#define GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

#ifndef GUCEF_ASSETSTORE_ETYPES_H
#include "gucefASSETSTORE_ETypes.h"
#define GUCEF_ASSETSTORE_ETYPES_H
#endif /* GUCEF_ASSETSTORE_ETYPES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#include "gucefASSETSTORE_CAssetCatalogue.h"
#define GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKRECORD_H
#include "gucefASSETSTORE_CAssetPackRecord.h"
#define GUCEF_ASSETSTORE_CASSETPACKRECORD_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKRECORD_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANREPORT_H
#include "gucefASSETSTORE_CAssetStorageScanReport.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANREPORT_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANREPORT_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORAGESCANOBSERVER_H
#include "gucefASSETSTORE_CIAssetStorageScanObserver.h"
#define GUCEF_ASSETSTORE_CIASSETSTORAGESCANOBSERVER_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORAGESCANOBSERVER_H ? */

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

class CPrimaryAssetStore;

/**
 *  The storage scan of the primary store: what is placed in the original area of its locations,
 *  "<location>/original/<vendor>/<pack>/", is a pack (ListPackFolders() is the one place that says so). A run, on the
 *  calling thread:
 *
 *  - makes the area folders of every location that is reachable; a location whose root cannot be reached is offline:
 *    nothing is made there and nothing is taken to be missing;
 *  - adopts every pack folder the catalogue does not know (CAssetIngestPipeline::Adopt()): it is registered where it
 *    is, with the facts of the documents that an earlier life of it left in its intermediate folder;
 *  - looks at the packs the catalogue has. The first look at a pack the scan has no record of the files of (a pack that
 *    an earlier version registered) changes nothing of it: neither its asset rows, its state, its licence nor its index.
 *    The files are recorded as they are, by size and modification time without reading them, and where they differ from
 *    the catalogue that is reported. From the next look on, what differs from that record is applied: files that were
 *    added, changed or removed are found by size and modification time and only new and changed files are read for their
 *    digest; a removed file and a pack whose folder is gone are marked missing, never deleted, and recover when the
 *    files return; a changed licence file or licence setting of content placed by hand is taken over;
 *  - leaves a pack with a file that changed within the settle time for the next run.
 *
 *  A folder is only taken for a new pack when nothing says it is something else: a pack of the catalogue in any state,
 *  an ingest that works on it, a pack registered under a location that is not configured or that is the same storage,
 *  a pack folder that differs only in case, what an earlier pack of this catalogue left behind, and the folders that file
 *  servers make for themselves are left alone. A location whose root is empty while packs are registered there is taken
 *  to be unreachable.
 *
 *  Nothing below an original area is ever written, moved or deleted by a run, also not when a step fails. A pack that
 *  fails is reported and tried again at the next run; the others go on.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetStorageScan
{
    public:

    explicit CAssetStorageScan( CPrimaryAssetStore& store, CIAssetStorageScanObserver* observer = GUCEF_NULL,
                                const CORE::CFutureResultSource* cancel = GUCEF_NULL );
    ~CAssetStorageScan();

    /** OK when the run went over every location (single packs may have failed), CANCELLED when it was asked to stop */
    TAssetStoreStatus Run( CAssetStorageScanReport& report );

    /**
     *  Which folders of an original area are packs: "<vendor>/<pack>" for every folder two levels down. 'looseFiles' are
     *  the files above that level, which cannot be a pack where they are: the folder of a pack is two levels below the
     *  area. Names that start with a dot and the folders that file servers make for themselves are left out
     */
    static void ListPackFolders( const CORE::CString& originalFolder, CORE::CString::StringVector& packFolders, CORE::CString::StringVector& looseFiles );

    private:

    class SFile
    {
        public:

        Int64 sizeBytes;
        Int64 modifiedMs;
        CORE::CString digest;
        bool missing;
        SFile( void ) : sizeBytes( 0 ), modifiedMs( 0 ), digest(), missing( false ) {}
    };
    typedef GUCEF::map< CORE::CString, SFile > TFileMap;      /**< by the path below the original folder of a pack */

    struct SKnownPack
    {
        CORE::CString packId;
        CORE::CString packFolder;
    };
    typedef GUCEF::vector< SKnownPack > TKnownPackVector;

    bool IsCancelRequested( void ) const;
    void ScanLocation( const CORE::CString& locationId, CAssetStorageScanReport& report );
    void AdoptFolder( const CORE::CString& locationId, const CORE::CString& packFolder, const CORE::CString& orphanPackId, CAssetStorageScanReport& report );
    void ScanPack( const CORE::CString& locationId, const SKnownPack& known, CAssetStorageScanReport& report );
    /** The files of a pack folder with their sizes and times; false when one of the files below it changed within the settle time */
    bool ListPackFiles( const CORE::CString& originalFolder, TFileMap& files ) const;
    TAssetStoreStatus LoadScanRow( const CORE::CString& packId, CAssetCatalogue::TRow& row ) const;
    TAssetStoreStatus StoreScanRow( const CORE::CString& packId, CAssetCatalogue::TRow& row );
    TAssetStoreStatus LoadFileRows( const CORE::CString& packId, TFileMap& files ) const;
    TAssetStoreStatus StoreFileRows( const CORE::CString& packId, const TFileMap& files );
    /** The rows of the files of a pack are these and no others */
    TAssetStoreStatus ReplaceFileRows( const CORE::CString& packId, const TFileMap& files );
    /** The files of the folder of a pack as the rows of its assets have them; the members of archive files are left out */
    TAssetStoreStatus ListCatalogueFiles( const CAssetPackRecord& pack, TFileMap& files ) const;
    /** The first look at a pack: its files are recorded as they are, differences with the catalogue are reported and nothing of the pack changes */
    void TakeBaseline( const CORE::CString& locationId, const SKnownPack& known, const CAssetPackRecord& pack, const TFileMap& disk, CAssetStorageScanReport& report );
    TAssetStoreStatus SetBaselineTaken( const CORE::CString& packId );
    /** Whether the storage of a location is there: asked again before anything is taken to be missing */
    bool IsLocationReachable( const CORE::CString& locationId );
    void ReportUnreachable( const CORE::CString& locationId, const CORE::CString& path, const CORE::CString& packId, CAssetStorageScanReport& report );
    TAssetStoreStatus SetPackState( const CORE::CString& packId, TAssetPackState state, const CORE::CString& reason );
    bool MarkMissing( const CAssetPackRecord& pack, const CORE::CString& reason );
    bool RestoreMissing( CAssetPackRecord& pack );
    /**
     *  Takes over a change of the licence file or of the licence settings of a pack from disk; true when the licence of
     *  the pack changed. The first look records what the licence is resolved from and applies nothing: 'notApplied' then
     *  says what would differ
     */
    bool CheckLicence( const CAssetPackRecord& pack, CORE::CString& notApplied );

    /**
     *  Judges the recorded licence of a pack that does not allow commercial use again, from its name, address and text:
     *  by the rules of its store as they are (a price tier is no licence term), and by "commercialAcquisitions" of the
     *  licence settings. A record that allows it then is written, keeping the flags that are not about commercial use
     *  (model training, engine); 'pack' is read again. True when the record changed
     */
    bool CorrectLicence( CAssetPackRecord& pack );
    TAssetStoreStatus ApplyLicence( const CAssetPackRecord& pack, const CAssetLicence& licence );

    CAssetStorageScan( const CAssetStorageScan& src );              /**< not implemented */
    CAssetStorageScan& operator=( const CAssetStorageScan& src );   /**< not implemented */

    private:

    CPrimaryAssetStore& m_store;
    CIAssetStorageScanObserver* m_observer;             /**< not owned, never GUCEF_NULL after construction */
    CIAssetStorageScanObserver m_noObserver;
    const CORE::CFutureResultSource* m_cancel;          /**< not owned, may be GUCEF_NULL */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H ? */
