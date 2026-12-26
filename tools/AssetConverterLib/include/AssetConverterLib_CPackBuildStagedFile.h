/*
 *  AssetConverterLib: a file of the staged content of an output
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H
#define ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** a file of the staged content of an output */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildStagedFile
{
    public:

    CPackBuildStagedFile( void );

    const CORE::CString& GetPackPath( void ) const { return m_packPath; }
    void SetPackPath( const CORE::CString& value ) { m_packPath = value; }

    /** In the cache or a store */
    const CORE::CString& GetVfsPath( void ) const { return m_vfsPath; }
    void SetVfsPath( const CORE::CString& value ) { m_vfsPath = value; }

    UInt64 GetSize( void ) const { return m_size; }
    void SetSize( UInt64 value ) { m_size = value; }

    /** 64 lower case hex digits */
    const CORE::CString& GetSha256( void ) const { return m_sha256; }
    void SetSha256( const CORE::CString& value ) { m_sha256 = value; }

    const CORE::CString& GetContentClass( void ) const { return m_contentClass; }
    void SetContentClass( const CORE::CString& value ) { m_contentClass = value; }

    /** A kind id, for the compression rules */
    const CORE::CString& GetItemType( void ) const { return m_itemType; }
    void SetItemType( const CORE::CString& value ) { m_itemType = value; }

    const CORE::CString& GetItemId( void ) const { return m_itemId; }
    void SetItemId( const CORE::CString& value ) { m_itemId = value; }

    /** The compression, "store", "zstd", "lz4", "zlib" or "passthrough"; empty for the rules of the configuration */
    const CORE::CString& GetCodec( void ) const { return m_codec; }
    void SetCodec( const CORE::CString& value ) { m_codec = value; }

    /** Of a nested archive, empty for none */
    const CORE::CString& GetArchiveType( void ) const { return m_archiveType; }
    void SetArchiveType( const CORE::CString& value ) { m_archiveType = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_packPath;
    CORE::CString m_vfsPath;
    UInt64 m_size;
    CORE::CString m_sha256;
    CORE::CString m_contentClass;
    CORE::CString m_itemType;
    CORE::CString m_itemId;
    CORE::CString m_codec;
    CORE::CString m_archiveType;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildStagedFile > TPackBuildStagedFileVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H ? */
