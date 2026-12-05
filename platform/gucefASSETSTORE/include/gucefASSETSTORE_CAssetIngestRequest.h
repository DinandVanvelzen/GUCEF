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

#ifndef GUCEF_ASSETSTORE_CASSETINGESTREQUEST_H
#define GUCEF_ASSETSTORE_CASSETINGESTREQUEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETSTOREITEM_H
#include "gucefASSETSTORE_CAssetStoreItem.h"
#define GUCEF_ASSETSTORE_CASSETSTOREITEM_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREITEM_H ? */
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
 *  What to ingest into the primary store: a download in the staging area of a location, or a folder or
 *  archive on disk (any VFS path). For a pack of a store the item describes it; when only its id is given the ingest
 *  asks the store for the details. Empty overrides take the policy of the source: 'keep' ("original", "converted",
 *  "both"), 'locationId' and 'duplicatePolicy' ("skip", "keep"). 'copyContent' tells whether a pack from disk is copied
 *  into the location or referenced in place; -1 takes the setting copyDiskPacks.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetIngestRequest : public CORE::CIDataNodeSerializable
{
    public:

    CORE::CString sourceId;                 /**< the store id, or "disk" */
    CORE::CString itemId;
    CAssetStoreItem item;
    CORE::CString contentPath;              /**< the VFS folder or archive with the files */
    Int32 copyContent;
    CORE::CString keep;
    CORE::CString locationId;
    CORE::CString duplicatePolicy;
    CORE::CString downloadJobId;
    CORE::CString formatId;                 /**< the format of the store the download was, empty when not known */
    CORE::CString expectedRevision;         /**< the tagged effective revision the library sync planned with; empty: the ingest derives it from the item */
    CORE::CString syncJobId;                /**< the library sync job of the download, empty for a manual download */
    CORE::CString verifyPackId;             /**< a download again of the originals of this pack: the same files make it a duplicate of that pack (whatever the revision), other files a new pack */
    bool repairOriginals;                   /**< with verifyPackId: when the files are the same, original files of that pack that are missing or do not match their digest are put back from the download */
    CORE::CString licenceClass;             /**< a licence class of the vocabulary the pack gets whatever the files and the item say (the setting of an upload root); empty: the licence comes from the item and the licence rules */
    bool machineCaller;                     /**< asked by a machine or another caller that is not the owner: the licence rules apply to it whatever the licence settings say */
    UInt32 conversionThreads;               /**< in process only, not serialized: the converter threads of the convert step (CAssetConversionRequest::maxThreads); 0: the converter's own */
    CORE::CString conversionThreadPoolName; /**< in process only, not serialized: the thread pool of the convert step; empty: the converter's own */

    CAssetIngestRequest( void );
    virtual ~CAssetIngestRequest() GUCEF_VIRTUAL_OVERRIDE;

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

#endif /* GUCEF_ASSETSTORE_CASSETINGESTREQUEST_H ? */
