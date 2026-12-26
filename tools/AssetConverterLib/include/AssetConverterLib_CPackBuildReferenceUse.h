/*
 *  AssetConverterLib: a reference of an index file with the file it leads to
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEUSE_H
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEUSE_H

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

/** a reference of an index file with the file it leads to */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildReferenceUse
{
    public:

    CPackBuildReferenceUse( void );

    const CORE::CString& GetIndexId( void ) const { return m_indexId; }
    void SetIndexId( const CORE::CString& value ) { m_indexId = value; }

    const CORE::CString& GetPlace( void ) const { return m_place; }
    void SetPlace( const CORE::CString& value ) { m_place = value; }

    /** As it stands in the source file */
    const CORE::CString& GetValue( void ) const { return m_value; }
    void SetValue( const CORE::CString& value ) { m_value = value; }

    /** "<mount>:/<path>", empty for an ignored root */
    const CORE::CString& GetSourcePath( void ) const { return m_sourcePath; }
    CORE::CString& GetSourcePath( void ) { return m_sourcePath; }
    void SetSourcePath( const CORE::CString& value ) { m_sourcePath = value; }

    /** Empty when no item has the source */
    const CORE::CString& GetItemId( void ) const { return m_itemId; }
    void SetItemId( const CORE::CString& value ) { m_itemId = value; }

    bool IsIgnored( void ) const { return m_ignored; }
    void SetIsIgnored( bool value ) { m_ignored = value; }

    /** For the variant, empty while it is not known */
    const CORE::CString& GetNewValue( void ) const { return m_newValue; }
    void SetNewValue( const CORE::CString& value ) { m_newValue = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_indexId;
    CORE::CString m_place;
    CORE::CString m_value;
    CORE::CString m_sourcePath;
    CORE::CString m_itemId;
    bool m_ignored;
    CORE::CString m_newValue;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildReferenceUse > TPackBuildReferenceUseVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEUSE_H ? */
