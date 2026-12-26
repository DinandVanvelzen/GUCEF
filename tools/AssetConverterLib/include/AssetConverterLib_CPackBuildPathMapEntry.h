/*
 *  AssetConverterLib: where a source file is in the packs of a variant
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPATHMAPENTRY_H
#define ASSETCONVERTERLIB_CPACKBUILDPATHMAPENTRY_H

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

/** where a source file is in the packs of a variant */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildPathMapEntry
{
    public:

    CPackBuildPathMapEntry( void );

    /** "<mount>:/<path>" */
    const CORE::CString& GetSourcePath( void ) const { return m_sourcePath; }
    void SetSourcePath( const CORE::CString& value ) { m_sourcePath = value; }

    const CORE::CString& GetItemId( void ) const { return m_itemId; }
    void SetItemId( const CORE::CString& value ) { m_itemId = value; }

    const CORE::CString& GetPackId( void ) const { return m_packId; }
    void SetPackId( const CORE::CString& value ) { m_packId = value; }

    /** Empty for an item that is left out */
    const CORE::CString& GetPackPath( void ) const { return m_packPath; }
    void SetPackPath( const CORE::CString& value ) { m_packPath = value; }

    bool IsRequired( void ) const { return m_required; }
    void SetIsRequired( bool value ) { m_required = value; }

    bool IsPrimary( void ) const { return m_primary; }
    void SetIsPrimary( bool value ) { m_primary = value; }

    /** Of the file in the pack, 0 while it is not known */
    UInt64 GetSize( void ) const { return m_size; }
    void SetSize( UInt64 value ) { m_size = value; }

    const CORE::CString& GetSha256( void ) const { return m_sha256; }
    void SetSha256( const CORE::CString& value ) { m_sha256 = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_sourcePath;
    CORE::CString m_itemId;
    CORE::CString m_packId;
    CORE::CString m_packPath;
    bool m_required;
    bool m_primary;
    UInt64 m_size;
    CORE::CString m_sha256;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildPathMapEntry > TPackBuildPathMapEntryVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDPATHMAPENTRY_H ? */
