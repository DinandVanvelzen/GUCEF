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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDCRATETYPES_H
#define GUCEF_ASSETPLUGIN_USD_CUSDCRATETYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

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
 *  The value type numbers of a crate file (the type byte of a value representation). The numbers are part of the file
 *  format: 0 is reserved, types are only ever added at the end.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdCrateTypes
{
    public:

    enum EType
    {
        TYPE_INVALID = 0,
        TYPE_BOOL = 1,
        TYPE_UCHAR = 2,
        TYPE_INT = 3,
        TYPE_UINT = 4,
        TYPE_INT64 = 5,
        TYPE_UINT64 = 6,
        TYPE_HALF = 7,
        TYPE_FLOAT = 8,
        TYPE_DOUBLE = 9,
        TYPE_STRING = 10,
        TYPE_TOKEN = 11,
        TYPE_ASSET_PATH = 12,
        TYPE_MATRIX2D = 13,
        TYPE_MATRIX3D = 14,
        TYPE_MATRIX4D = 15,
        TYPE_QUATD = 16,
        TYPE_QUATF = 17,
        TYPE_QUATH = 18,
        TYPE_VEC2D = 19,
        TYPE_VEC2F = 20,
        TYPE_VEC2H = 21,
        TYPE_VEC2I = 22,
        TYPE_VEC3D = 23,
        TYPE_VEC3F = 24,
        TYPE_VEC3H = 25,
        TYPE_VEC3I = 26,
        TYPE_VEC4D = 27,
        TYPE_VEC4F = 28,
        TYPE_VEC4H = 29,
        TYPE_VEC4I = 30,
        TYPE_DICTIONARY = 31,
        TYPE_TOKEN_LIST_OP = 32,
        TYPE_STRING_LIST_OP = 33,
        TYPE_PATH_LIST_OP = 34,
        TYPE_REFERENCE_LIST_OP = 35,
        TYPE_INT_LIST_OP = 36,
        TYPE_INT64_LIST_OP = 37,
        TYPE_UINT_LIST_OP = 38,
        TYPE_UINT64_LIST_OP = 39,
        TYPE_PATH_VECTOR = 40,
        TYPE_TOKEN_VECTOR = 41,
        TYPE_SPECIFIER = 42,
        TYPE_PERMISSION = 43,
        TYPE_VARIABILITY = 44,
        TYPE_VARIANT_SELECTION_MAP = 45,
        TYPE_TIME_SAMPLES = 46,
        TYPE_PAYLOAD = 47,
        TYPE_DOUBLE_VECTOR = 48,
        TYPE_LAYER_OFFSET_VECTOR = 49,
        TYPE_STRING_VECTOR = 50,
        TYPE_VALUE_BLOCK = 51,
        TYPE_VALUE = 52,
        TYPE_UNREGISTERED_VALUE = 53,
        TYPE_UNREGISTERED_VALUE_LIST_OP = 54,
        TYPE_PAYLOAD_LIST_OP = 55,
        TYPE_TIME_CODE = 56,
        TYPE_PATH_EXPRESSION = 57,
        TYPE_RELOCATES = 58,
        TYPE_SPLINE = 59,
        TYPE_ANIMATION_BLOCK = 60
    };

    /** The highest type number this reader knows */
    static const UInt32 MaxKnownType = 60;

    /** The name of a type as the crate sources name it, "unknown" for a number that is not a type */
    static const char* GetName( UInt32 type );

    /** True for the types that a value representation can mark as an array */
    static bool SupportsArray( UInt32 type );

    private:

    CUsdCrateTypes( void );     /**< not implemented: only static members */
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDCRATETYPES_H ? */
