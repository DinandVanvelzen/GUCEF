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

#ifndef GUCEF_ASSETSTORE_CASSETSEARCHHIT_H
#define GUCEF_ASSETSTORE_CASSETSEARCHHIT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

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
 *  One result of a search of the primary store: an asset, or a pack when the query asked for packs (the asset
 *  fields are empty then). The VFS path is that of the file of the asset or the root of the pack; available is false
 *  when its storage location is not reachable now.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetSearchHit : public CORE::CIDataNodeSerializable
{
    public:

    CORE::CString assetId;
    CORE::CString packId;
    CORE::CString name;                          /**< the name of the asset, the title of a pack */
    CORE::CString kind;
    CORE::CString categoryId;
    CORE::CString sourceId;
    CORE::CString seller;
    CORE::CString packTitle;
    CORE::CString licenceClass;
    CORE::CString locationId;
    CORE::CString vfsPath;
    bool available;
    Int64 score;
    Int64 sizeBytes;
    Int64 ingestedAtMs;
    Int64 currentRevision;                       /**< the current revision of the asset, 0 for the plain conversion of its original or for a pack */
    bool needsReview;                            /**< the current revision of the asset (of an asset of the pack) has entries withheld */
    Int64 adjustedAssets;                        /**< an asset: 1 when its current revision adjusts it; a pack: the number of its assets that are adjusted */

    CAssetSearchHit( void );
    virtual ~CAssetSearchHit() GUCEF_VIRTUAL_OVERRIDE;

    /** Every member back to its default */
    void Clear( void );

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

#endif /* GUCEF_ASSETSTORE_CASSETSEARCHHIT_H ? */
