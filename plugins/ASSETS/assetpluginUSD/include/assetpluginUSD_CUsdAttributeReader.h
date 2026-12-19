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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#include "assetpluginUSD_CUsdPrim.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H ? */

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
 *  Reads the attributes of a prim as the converters need them: numbers, tokens, flags and vectors with a default, and the
 *  value of an attribute at a time. Time samples between two samples are interpolated: numbers and vectors linearly,
 *  quaternions along the shortest arc; other values hold the earlier sample.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdAttributeReader
{
    public:

    /** The first number of a numeric attribute */
    static bool GetReal( const CUsdPrim& prim, const CORE::CString& name, Float64& out );

    static bool GetInt( const CUsdPrim& prim, const CORE::CString& name, Int64& out );

    static bool GetBool( const CUsdPrim& prim, const CORE::CString& name, bool& out );

    /** A token or a string */
    static bool GetText( const CUsdPrim& prim, const CORE::CString& name, CORE::CString& out );

    /** An asset path with the identifier of the layer that holds it */
    static bool GetAsset( const CUsdPrim& prim, const CORE::CString& name, CORE::CString& assetPath, CORE::CString& layerIdentifier );

    /** The first 'count' numbers of a numeric attribute (the components of a vector) */
    static bool GetVector( const CUsdPrim& prim, const CORE::CString& name, UInt32 count, Float64* out );

    /** All numbers of a numeric attribute: the elements of an array one after the other */
    static bool GetNumbers( const CUsdPrim& prim, const CORE::CString& name, GUCEF::vector< Float64 >& out );

    static bool GetIntegers( const CUsdPrim& prim, const CORE::CString& name, GUCEF::vector< Int64 >& out );

    /** The strings of a token or string array */
    static bool GetTexts( const CUsdPrim& prim, const CORE::CString& name, CORE::CString::StringVector& out );

    /** The value of the attribute at a time: the samples when it has any, else its value */
    static bool GetValueAt( const CUsdPrim& prim, const CORE::CString& name, Float64 time, CUsdValue& out );

    /** The value in the time samples at a time */
    static bool InterpolateSamples( const CUsdValue& samples, Float64 time, CUsdValue& out );

    /** The times the attribute has samples at */
    static void GetSampleTimes( const CUsdPrim& prim, const CORE::CString& name, GUCEF::vector< Float64 >& times );

    /** Adds the times to a sorted list of unique times */
    static void MergeTimes( const GUCEF::vector< Float64 >& times, GUCEF::vector< Float64 >& merged );

    /** The numbers of a value */
    static void GetValueNumbers( const CUsdValue& value, GUCEF::vector< Float64 >& out );

    private:

    CUsdAttributeReader( void );    /**< not implemented: only static members */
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H ? */
