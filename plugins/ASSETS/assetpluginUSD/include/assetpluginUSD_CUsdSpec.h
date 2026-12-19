/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSPEC_H
#define GUCEF_ASSETPLUGIN_USD_CUSDSPEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H
#include "assetpluginUSD_CUsdValue.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What one path of a layer holds: the kind of spec and its fields in file order. A prim spec has the fields
 *  "specifier", "typeName", "primChildren", "properties", "references", "payload", "inheritPaths", "specializes",
 *  "variantSelection", "variantSetNames", "apiSchemas" and so on; an attribute spec "typeName", "variability",
 *  "default", "timeSamples", "connectionPaths"; a relationship spec "targetPaths". The pseudo root "/" holds the
 *  metadata of the layer ("subLayers", "defaultPrim", "upAxis", "metersPerUnit", ...).
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdSpec
{
    public:

    /** The numbers of the spec types of a crate file */
    enum ESpecType
    {
        SPECTYPE_UNKNOWN = 0,
        SPECTYPE_ATTRIBUTE = 1,
        SPECTYPE_CONNECTION = 2,
        SPECTYPE_EXPRESSION = 3,
        SPECTYPE_MAPPER = 4,
        SPECTYPE_MAPPER_ARG = 5,
        SPECTYPE_PRIM = 6,
        SPECTYPE_PSEUDO_ROOT = 7,
        SPECTYPE_RELATIONSHIP = 8,
        SPECTYPE_RELATIONSHIP_TARGET = 9,
        SPECTYPE_VARIANT = 10,
        SPECTYPE_VARIANT_SET = 11
    };

    CUsdSpec( void );

    ESpecType GetSpecType( void ) const;

    void SetSpecType( ESpecType specType );

    UInt32 GetFieldCount( void ) const;

    const CORE::CString& GetFieldName( UInt32 index ) const;

    const CUsdValue& GetFieldValue( UInt32 index ) const;

    bool HasField( const CORE::CString& name ) const;

    /** The value of a field, NULL when the spec has none */
    const CUsdValue* FindField( const CORE::CString& name ) const;

    /** Sets a field: replaces the value of a field of that name, else appends */
    void SetField( const CORE::CString& name, const CUsdValue& value );

    bool operator==( const CUsdSpec& other ) const;

    private:

    ESpecType m_specType;
    GUCEF::vector< CORE::CString > m_fieldNames;
    GUCEF::vector< CUsdValue > m_fieldValues;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSPEC_H ? */
