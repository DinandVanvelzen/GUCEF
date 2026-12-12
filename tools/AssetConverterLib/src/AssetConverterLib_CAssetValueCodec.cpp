/*
 *  AssetConverterLib: the data node values of the look, sky, decal and volume classes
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

#include "AssetConverterLib_CAssetValueCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteFloat( CORE::CDataNode& node, const char* name, Float32 value, Float32 defaultValue )
{GUCEF_TRACE;

    if ( value == defaultValue )
        return false;
    node.SetAttribute( name, value );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteInt32( CORE::CDataNode& node, const char* name, Int32 value, Int32 defaultValue )
{GUCEF_TRACE;

    if ( value == defaultValue )
        return false;
    node.SetAttribute( name, value );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteUInt32( CORE::CDataNode& node, const char* name, UInt32 value, UInt32 defaultValue )
{GUCEF_TRACE;

    if ( value == defaultValue )
        return false;
    node.SetAttribute( name, value );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteBool( CORE::CDataNode& node, const char* name, bool value, bool defaultValue )
{GUCEF_TRACE;

    if ( value == defaultValue )
        return false;
    node.SetAttribute( name, value );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteString( CORE::CDataNode& node, const char* name, const CORE::CString& value, const CORE::CString& defaultValue )
{GUCEF_TRACE;

    if ( value == defaultValue )
        return false;
    node.SetAttribute( name, value );
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CAssetValueCodec::ReadFloat( const CORE::CDataNode& node, const char* name, Float32 defaultValue )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsFloat32( defaultValue );
}

/*-------------------------------------------------------------------------*/

Int32
CAssetValueCodec::ReadInt32( const CORE::CDataNode& node, const char* name, Int32 defaultValue )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsInt32( defaultValue );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetValueCodec::ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32 defaultValue )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsUInt32( defaultValue );
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::ReadBool( const CORE::CDataNode& node, const char* name, bool defaultValue )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsBool( defaultValue );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetValueCodec::ReadString( const CORE::CDataNode& node, const char* name, const CORE::CString& defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant value = node.GetAttributeValueOrChildValueByName( name );
    if ( value.IsNULLOrEmpty() )
        return defaultValue;
    return value.AsString();
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, const Float32* defaults, UInt32 count )
{GUCEF_TRACE;

    bool differs = false;
    for ( UInt32 i=0; i<count; ++i )
        if ( values[ i ] != defaults[ i ] )
            differs = true;
    if ( !differs )
        return false;
    CORE::CDataNode::TVariantVector list;
    for ( UInt32 i=0; i<count; ++i )
        list.push_back( CORE::CVariant( values[ i ] ) );
    node.SetValuesOfChildByName( name, list );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetValueCodec::ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, const Float32* defaults, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = defaults[ i ];
    CORE::CDataNode::TVariantVector list;
    if ( node.GetValuesOfChildByName( name, list ) )
        for ( UInt32 i=0; i<count && i<list.size(); ++i )
            values[ i ] = list[ i ].AsFloat32( defaults[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteFloatList( CORE::CDataNode& node, const char* name, const Float32* values, size_t count )
{GUCEF_TRACE;

    if ( 0 == count )
        return false;
    CORE::CDataNode::TVariantVector list;
    list.reserve( count );
    for ( size_t i=0; i<count; ++i )
        list.push_back( CORE::CVariant( values[ i ] ) );
    node.SetValuesOfChildByName( name, list );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetValueCodec::ReadFloatList( const CORE::CDataNode& node, const char* name, GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    values.clear();
    CORE::CDataNode::TVariantVector list;
    if ( !node.GetValuesOfChildByName( name, list ) )
        return;
    values.reserve( list.size() );
    for ( size_t i=0; i<list.size(); ++i )
        values.push_back( list[ i ].AsFloat32( 0.0f ) );
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteUInt32s( CORE::CDataNode& node, const char* name, const GUCEF::vector< UInt32 >& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return false;
    CORE::CDataNode::TVariantVector list;
    list.reserve( values.size() );
    for ( size_t i=0; i<values.size(); ++i )
        list.push_back( CORE::CVariant( values[ i ] ) );
    return node.SetValuesOfChildByName( name, list );
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteInt32s( CORE::CDataNode& node, const char* name, const GUCEF::vector< Int32 >& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return false;
    CORE::CDataNode::TVariantVector list;
    list.reserve( values.size() );
    for ( size_t i=0; i<values.size(); ++i )
        list.push_back( CORE::CVariant( values[ i ] ) );
    return node.SetValuesOfChildByName( name, list );
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::WriteStrings( CORE::CDataNode& node, const char* name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return false;
    return node.SetValuesOfChildByName( name, values );
}

/*-------------------------------------------------------------------------*/

void
CAssetValueCodec::ReadUInt32s( const CORE::CDataNode& node, const char* name, GUCEF::vector< UInt32 >& values )
{GUCEF_TRACE;

    values.clear();
    CORE::CDataNode::TVariantVector list;
    if ( node.GetValuesOfChildByName( name, list ) )
    {
        values.reserve( list.size() );
        for ( size_t i=0; i<list.size(); ++i )
            values.push_back( list[ i ].AsUInt32( 0 ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetValueCodec::ReadInt32s( const CORE::CDataNode& node, const char* name, GUCEF::vector< Int32 >& values )
{GUCEF_TRACE;

    values.clear();
    CORE::CDataNode::TVariantVector list;
    if ( node.GetValuesOfChildByName( name, list ) )
    {
        values.reserve( list.size() );
        for ( size_t i=0; i<list.size(); ++i )
            values.push_back( list[ i ].AsInt32( 0 ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetValueCodec::ReadStrings( const CORE::CDataNode& node, const char* name, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    values.clear();
    node.GetValuesOfChildByName( name, values );
}

/*-------------------------------------------------------------------------*/

bool
CAssetValueCodec::IsEmptyNode( const CORE::CDataNode& node )
{GUCEF_TRACE;

    return !node.HasChildren() && 0 == node.GetAttCount();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
