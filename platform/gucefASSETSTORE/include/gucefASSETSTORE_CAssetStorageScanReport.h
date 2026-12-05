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

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANREPORT_H
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANREPORT_H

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

#ifndef GUCEF_ASSETSTORE_ETYPES_H
#include "gucefASSETSTORE_ETypes.h"
#define GUCEF_ASSETSTORE_ETYPES_H
#endif /* GUCEF_ASSETSTORE_ETYPES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANENTRY_H
#include "gucefASSETSTORE_CAssetStorageScanEntry.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANENTRY_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANENTRY_H ? */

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
 *  The report of a storage scan: the counts, and a line for every folder the scan did something with or left out for a
 *  reason. Serialised with the counts in the child "counts" and the lines in the array "items".
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetStorageScanReport : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< CAssetStorageScanEntry > TEntryVector;

    static const UInt32 MaxEntries = 1000;      /**< lines that are kept; the counts count every case */

    TAssetStoreStatus status;
    CORE::CString message;
    UInt32 locations;                   /**< locations that were scanned */
    UInt32 offline;                     /**< locations that cannot be reached */
    UInt32 packs;                       /**< pack folders and packs of the catalogue that were looked at */
    UInt32 adopted;
    UInt32 updated;
    UInt32 unchanged;
    UInt32 missing;                     /**< packs whose folder is gone, found by this run */
    UInt32 recovered;
    UInt32 licenceChanges;
    UInt32 settling;
    UInt32 busy;
    UInt32 notPacks;
    UInt32 duplicates;                  /**< adopted packs with the files of another one */
    UInt32 differs;                     /**< packs the first look found other than the catalogue has them, nothing applied */
    UInt32 failed;
    UInt32 filesAdded;
    UInt32 filesChanged;
    UInt32 filesMissing;
    UInt32 filesReturned;
    UInt32 filesHashed;                 /**< files and archive members whose content was read for a digest */
    TEntryVector entries;

    CAssetStorageScanReport( void );
    virtual ~CAssetStorageScanReport() GUCEF_VIRTUAL_OVERRIDE;

    void Add( const CORE::CString& locationId, const CORE::CString& path, const CORE::CString& packId, const CORE::CString& action,
              const CORE::CString& message, const CORE::CString& duplicateOfPackId = CORE::CString::Empty );

    /** The first line of the path with the action, GUCEF_NULL when there is none; an empty path or action matches every one */
    const CAssetStorageScanEntry* Find( const CORE::CString& path, const CORE::CString& action ) const;

    CORE::CString ToSummaryText( void ) const;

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

#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANREPORT_H ? */
