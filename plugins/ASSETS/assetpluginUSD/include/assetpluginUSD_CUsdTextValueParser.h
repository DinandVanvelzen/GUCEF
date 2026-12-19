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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTVALUEPARSER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTVALUEPARSER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENSTREAM_H
#include "assetpluginUSD_CUsdTextTokenStream.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENSTREAM_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTTOKENSTREAM_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTTYPENAME_H
#include "assetpluginUSD_CUsdTextTypeName.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTTYPENAME_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTTYPENAME_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPATH_H
#include "assetpluginUSD_CUsdPath.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPATH_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPATH_H ? */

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
 *  Reads the values of the usda grammar from a token stream into CUsdValue objects: typed values of an attribute,
 *  dictionaries, time samples, reference and payload lists, path lists, name lists and layer offsets. Numbers are
 *  stored as the type states them (a float is rounded to a 32 bit float, a half to a 16 bit one), so that the layer of a
 *  text file compares equal to the layer of the same content in a crate file.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdTextValueParser
{
    public:

    explicit CUsdTextValueParser( CUsdTextTokenStream& stream );

    /** Reads the value of an attribute of this type: "1.5", "(1, 2, 3)", "[1, 2]", "\"text\"", "@asset@", a dictionary */
    bool ParseTypedValue( const CUsdTextTypeName& type, CUsdValue& out );

    /** Reads "{ type key = value ... }" into a dictionary with its keys in sorted order */
    bool ParseDictionary( CUsdValue& out );

    /** Reads a value of a metadata field that has no known type: the type follows from how the value is written */
    bool ParseInferredValue( CUsdValue& out );

    /** Reads "{ time : value, ... }" into time samples, sorted by time */
    bool ParseTimeSamples( const CUsdTextTypeName& type, CUsdValue& out );

    /** Reads a string or a list of strings */
    bool ParseNameList( CORE::CString::StringVector& names );

    /** Reads None, a scene path or a list of scene paths; relative paths are made absolute from 'anchor' */
    bool ParsePathList( const CUsdPath& anchor, CORE::CString::StringVector& paths );

    /** Reads None, a reference (payload) or a list of them into items of KIND_REFERENCE (KIND_PAYLOAD) */
    bool ParseReferenceList( bool isPayload, GUCEF::vector< CUsdValue >& items );

    /** Reads "(offset = 1; scale = 2)", the opening parenthesis is the current token */
    bool ParseLayerOffset( Float64& offset, Float64& scale );

    /** Reads a number of any notation, "inf" and "nan" included */
    bool ParseReal( Float64& value );

    /** Reads the braces of a block that is not interpreted, with everything inside it */
    bool SkipBraces( void );

    /** The absolute form of a scene path that is written relative to 'anchor' */
    static CORE::CString MakeAbsolutePath( const CUsdPath& anchor, const CORE::CString& text );

    private:

    CUsdTextValueParser( const CUsdTextValueParser& src );              /**< not implemented */
    CUsdTextValueParser& operator=( const CUsdTextValueParser& src );   /**< not implemented */

    bool ParseScalar( CUsdValue::EScalarType scalarType, CUsdValue& out );

    bool ParseElement( const CUsdTextTypeName& type, CUsdValue& out );

    bool ParseTuple( CUsdValue::EScalarType scalarType, UInt32 count, CUsdValue& out );

    bool ParseStringLike( CUsdValue::EKind kind, CUsdValue& out, bool append );

    bool ParseReference( bool isPayload, CUsdValue& out );

    bool ParseDictionaryEntry( GUCEF::map< CORE::CString, CUsdValue >& entries );

    bool ParseInferredArray( CUsdValue& out );

    bool ParseInferredNumber( CUsdValue& out );

    private:

    CUsdTextTokenStream& m_stream;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTVALUEPARSER_H ? */
