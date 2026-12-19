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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTREADER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDTEXTVALUEPARSER_H
#include "assetpluginUSD_CUsdTextValueParser.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDTEXTVALUEPARSER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTVALUEPARSER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#include "assetpluginUSD_CUsdLayer.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H ? */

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
 *  Reads a usda text file (and the text of a .usd file) into a CUsdLayer: the header, the layer metadata, prims with
 *  their metadata, attributes (default values, time samples, connections), relationships, variant sets, references,
 *  payloads, inherits, specializes, list editing keywords, dictionaries and the reorder statements. The layer has the
 *  same specs and fields as the crate reader gives for the same content: the same field names, the same value kinds
 *  (a prim's children are a list of tokens, a reference list is a list operation), dictionaries and variant selections
 *  in sorted key order.
 *
 *  Not read: the text of a spline (the block is skipped and the layer gets a warning) and array edit values (an error).
 *  Not thread-safe; one instance per read at a time.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdTextReader
{
    public:

    CUsdTextReader( void );

    ~CUsdTextReader();

    /** True when the bytes start with the "#usda " header */
    static bool IsText( const UInt8* bytes, UInt64 size );

    /** Reads a text file; 'out' is cleared first. 'error' says why a file was refused, with the line. */
    bool Read( const CORE::CDynamicBuffer& bytes, CUsdLayer& out, CORE::CString& error );

    bool Read( const char* text, UInt64 size, CUsdLayer& out, CORE::CString& error );

    private:

    CUsdTextReader( const CUsdTextReader& src );                /**< not implemented */
    CUsdTextReader& operator=( const CUsdTextReader& src );     /**< not implemented */

    enum EOwner
    {
        OWNER_LAYER = 0,
        OWNER_PRIM,
        OWNER_ATTRIBUTE,
        OWNER_RELATIONSHIP
    };

    private:

    bool ParseLayer( void );

    bool ParsePrim( const CUsdPath& parent, CORE::CString::StringVector& siblings );

    bool ParseBody( const CUsdPath& path, CORE::CString::StringVector& children, CORE::CString::StringVector& properties );

    bool ParseReorder( const CUsdPath& path );

    bool ParseVariantSet( const CUsdPath& path );

    bool ParseProperty( const CUsdPath& primPath, CORE::CString::StringVector& properties );

    bool ParseAttribute( const CUsdPath& primPath, CORE::CString::StringVector& properties, bool custom, Int32 variability, CUsdValue::EListOpSection section, bool hasKeyword );

    bool ParseRelationship( const CUsdPath& primPath, CORE::CString::StringVector& properties, bool custom, Int32 variability, CUsdValue::EListOpSection section );

    bool ParseConnections( const CUsdPath& attributePath, CUsdValue::EListOpSection section );

    bool ParseMetadata( EOwner owner, const CUsdPath& path );

    bool ParseMetadataValue( EOwner owner, const CUsdPath& path, const CORE::CString& key, CUsdValue::EListOpSection section, bool hasKeyword );

    bool ParseGenericMetadata( const CUsdPath& path, const CORE::CString& key, CUsdValue::EListOpSection section, bool hasKeyword );

    bool ParseVariantSelections( const CUsdPath& path );

    bool ParseVariantSets( const CUsdPath& path, CUsdValue::EListOpSection section );

    bool ParseSubLayers( const CUsdPath& path );

    bool ParseRelocates( EOwner owner, const CUsdPath& path );

    bool ParseSubstitutions( const CUsdPath& path, const CORE::CString& key );

    /** Adds the specs of the targets of a relationship or the connections of an attribute and lists them as children */
    void AddTargetSpecs( const CUsdPath& owner, CUsdSpec::ESpecType specType, const char* childrenField, const CORE::CString::StringVector& targets, bool append );

    void SetField( const CUsdPath& path, const char* name, const CUsdValue& value );

    void SetTokenList( const CUsdPath& path, const char* name, const CORE::CString::StringVector& tokens );

    void ApplyListOp( const CUsdPath& path, const char* field, CUsdValue::EKind itemKind, CUsdValue::EListOpSection section, const GUCEF::vector< CUsdValue >& items );

    void ApplyStringListOp( const CUsdPath& path, const char* field, CUsdValue::EKind itemKind, CUsdValue::EListOpSection section, const CORE::CString::StringVector& strings );

    static CUsdValue MakeBool( bool value );

    static bool IsValidIdentifier( const CORE::CString& name );

    private:

    CUsdLayer* m_layer;
    CUsdTextTokenStream* m_stream;
    CUsdTextValueParser* m_values;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDTEXTREADER_H ? */
