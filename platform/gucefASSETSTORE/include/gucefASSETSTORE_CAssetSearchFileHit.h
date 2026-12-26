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

#ifndef GUCEF_ASSETSTORE_CASSETSEARCHFILEHIT_H
#define GUCEF_ASSETSTORE_CASSETSEARCHFILEHIT_H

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
 *  One result of a search of the primary store that asked for files: one file of a pack. A file that belongs to several
 *  assets is one result, under the asset with the highest score of the search and, among equal scores, the lowest id. The
 *  path is that of the file relative to the root of its pack, the name its last segment, the VFS path the place to read
 *  it; available is false when its storage location is not reachable now or the file is recorded as missing.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetSearchFileHit : public CORE::CIDataNodeSerializable
{
    public:

    CORE::CString m_assetId;
    CORE::CString m_assetName;
    CORE::CString m_kind;                          /**< of the asset */
    CORE::CString m_categoryId;                    /**< of the asset */
    CORE::CString m_packId;
    CORE::CString m_packTitle;
    CORE::CString m_sourceId;
    CORE::CString m_seller;
    CORE::CString m_licenceClass;
    CORE::CString m_locationId;
    CORE::CString m_path;
    CORE::CString m_name;
    CORE::CString m_digest;                        /**< SHA-256, lower case hexadecimal */
    CORE::CString m_role;
    CORE::CString m_vfsPath;
    Int64 m_sizeBytes;
    Int64 m_score;
    bool m_available;

    CAssetSearchFileHit( void );
    virtual ~CAssetSearchFileHit() GUCEF_VIRTUAL_OVERRIDE;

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

#endif /* GUCEF_ASSETSTORE_CASSETSEARCHFILEHIT_H ? */
