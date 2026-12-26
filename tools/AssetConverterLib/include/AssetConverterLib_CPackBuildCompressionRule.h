/*
 *  AssetConverterLib: a compression rule of a pack configuration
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCOMPRESSIONRULE_H
#define ASSETCONVERTERLIB_CPACKBUILDCOMPRESSIONRULE_H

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

/** a compression rule of a pack configuration */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildCompressionRule
{
    public:

    CPackBuildCompressionRule( void );

    /** Item types, empty for any */
    const CORE::CString::StringVector& GetTypes( void ) const { return m_types; }
    CORE::CString::StringVector& GetTypes( void ) { return m_types; }

    /** Patterns of the path in the pack, empty for any */
    const CORE::CString::StringVector& GetPaths( void ) const { return m_paths; }
    CORE::CString::StringVector& GetPaths( void ) { return m_paths; }

    /** "store", "zstd", "lz4", "zlib" or "passthrough" */
    const CORE::CString& GetCodec( void ) const { return m_codec; }
    void SetCodec( const CORE::CString& value ) { m_codec = value; }

    /** 0 for the level of the configuration when the codec is its default one, else for that of the codec */
    Int32 GetLevel( void ) const { return m_level; }
    void SetLevel( Int32 value ) { m_level = value; }

    /** Small entries share blocks */
    bool IsSolid( void ) const { return m_solid; }
    void SetIsSolid( bool value ) { m_solid = value; }

    /** Compression scope override: empty inherits configuration default, "block", or "stream" */
    const CORE::CString& GetScope( void ) const { return m_scope; }
    void SetScope( const CORE::CString& value ) { m_scope = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString::StringVector m_types;
    CORE::CString::StringVector m_paths;
    CORE::CString m_codec;
    Int32 m_level;
    bool m_solid;
    CORE::CString m_scope;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildCompressionRule > TPackBuildCompressionRuleVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDCOMPRESSIONRULE_H ? */
