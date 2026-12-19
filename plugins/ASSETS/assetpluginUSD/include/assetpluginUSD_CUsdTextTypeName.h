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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTTYPENAME_H
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTTYPENAME_H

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
 *  What a value type name of the text format ("float3", "color3f[]", "token", "matrix4d", "asset", "bool") says about
 *  the values: how they are written and what a CUsdValue of that type holds. Roles (point, vector, normal, color,
 *  texCoord, frame) are the same value as their plain type.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdTextTypeName
{
    public:

    enum EFamily
    {
        FAMILY_UNKNOWN = 0,
        FAMILY_NUMERIC,
        FAMILY_STRING,
        FAMILY_TOKEN,
        FAMILY_ASSET,
        FAMILY_PATH_EXPRESSION,
        FAMILY_DICTIONARY,
        FAMILY_OPAQUE
    };

    CUsdTextTypeName( void );

    /** Parses a type name with an optional "[]"; false when the name is not a type of the format */
    static bool Parse( const CORE::CString& typeName, CUsdTextTypeName& out );

    EFamily GetFamily( void ) const;

    CUsdValue::EScalarType GetScalarType( void ) const;

    CUsdValue::EShape GetShape( void ) const;

    UInt32 GetDimension( void ) const;

    bool IsArray( void ) const;

    /** The same type without the array brackets */
    CUsdTextTypeName GetElementType( void ) const;

    private:

    EFamily m_family;
    CUsdValue::EScalarType m_scalarType;
    CUsdValue::EShape m_shape;
    UInt32 m_dimension;
    bool m_isArray;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTTYPENAME_H ? */
