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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetpluginUSD_CUsdCrateTypes.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const g_typeNames[] =
{
    "Invalid", "Bool", "UChar", "Int", "UInt", "Int64", "UInt64", "Half", "Float", "Double", "String", "Token", "AssetPath",
    "Matrix2d", "Matrix3d", "Matrix4d", "Quatd", "Quatf", "Quath", "Vec2d", "Vec2f", "Vec2h", "Vec2i", "Vec3d", "Vec3f", "Vec3h",
    "Vec3i", "Vec4d", "Vec4f", "Vec4h", "Vec4i", "Dictionary", "TokenListOp", "StringListOp", "PathListOp", "ReferenceListOp",
    "IntListOp", "Int64ListOp", "UIntListOp", "UInt64ListOp", "PathVector", "TokenVector", "Specifier", "Permission",
    "Variability", "VariantSelectionMap", "TimeSamples", "Payload", "DoubleVector", "LayerOffsetVector", "StringVector",
    "ValueBlock", "Value", "UnregisteredValue", "UnregisteredValueListOp", "PayloadListOp", "TimeCode", "PathExpression",
    "Relocates", "Spline", "AnimationBlock"
};

/*-------------------------------------------------------------------------*/

const char*
CUsdCrateTypes::GetName( UInt32 type )
{GUCEF_TRACE;

    if ( type > MaxKnownType )
        return "unknown";
    return g_typeNames[ type ];
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateTypes::SupportsArray( UInt32 type )
{GUCEF_TRACE;

    return ( type >= TYPE_BOOL && type <= TYPE_VEC4I ) || TYPE_TIME_CODE == type || TYPE_PATH_EXPRESSION == type;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
