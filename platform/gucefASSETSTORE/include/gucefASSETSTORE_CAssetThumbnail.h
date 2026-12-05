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

#ifndef GUCEF_ASSETSTORE_CASSETTHUMBNAIL_H
#define GUCEF_ASSETSTORE_CASSETTHUMBNAIL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_ASSETSTORE_ETYPES_H
#include "gucefASSETSTORE_ETypes.h"
#define GUCEF_ASSETSTORE_ETYPES_H
#endif /* GUCEF_ASSETSTORE_ETYPES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTHUMBNAILKEY_H
#include "gucefASSETSTORE_CAssetThumbnailKey.h"
#define GUCEF_ASSETSTORE_CASSETTHUMBNAILKEY_H
#endif /* GUCEF_ASSETSTORE_CASSETTHUMBNAILKEY_H ? */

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
 *  A picture the asset store service serves: a thumbnail or contact sheet of an asset of the catalogue (the asset id and
 *  the key), or the listing picture of an item of an online store (the address). The pixels and the encoded bytes are
 *  not part of the DataNode form: the wire form of the pictures is defined with the remote contract.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetThumbnail : public CORE::CIDataNodeSerializable
{
    public:

    CORE::CString assetId;
    CAssetThumbnailKey key;
    CORE::CString url;               /**< the address of a listing picture */
    CORE::CString vfsPath;           /**< the VFS path of the stored picture of a thumbnail of the catalogue: the client reads it like any other file of the service */
    UInt32 size;                     /**< the size asked for: the most pixels on the longest side */
    CORE::CString kind;              /**< "thumbnail", "sheet", "listing" */
    TAssetStoreStatus status;
    CORE::CString message;           /**< what went wrong, empty on success */
    IMAGE::TPixelMapPtr pixels;      /**< 8 bit RGBA, null without a picture; not serialised */
    CORE::CDynamicBuffer encoded;    /**< PNG bytes when the producer has them; serialised (base64) only when a picture is sent to the service (PutThumbnail) */

    CAssetThumbnail( void );
    virtual ~CAssetThumbnail() GUCEF_VIRTUAL_OVERRIDE;

    /** Every member back to its default */
    void Clear( void );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* CloneableTypeName( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

typedef GUCEF::vector< CAssetThumbnail > TAssetThumbnailVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETTHUMBNAIL_H ? */
