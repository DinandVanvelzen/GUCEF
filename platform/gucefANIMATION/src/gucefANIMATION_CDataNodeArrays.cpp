/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include <string.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefANIMATION_CDataNodeArrays.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CDataNodeArrays::Encoding = "base64-le";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Decodes base64 text into 'bytes'; false for text that is not base64 */
bool
DecodeBytes( const CORE::CString& text, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;
    if ( text.IsNULLOrEmpty() )
    {
        bytes.SetDataSize( 0 );
        return true;
    }
    bytes.SetBufferSize( text.ByteSize(), false );
    UInt32 used = 0;
    if ( !CORE::Base64Decode( text, bytes.GetBufferPtr(), bytes.GetBufferSize(), used ) )
        return false;
    bytes.SetDataSize( used );
    return true;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CDataNodeArrays::IsEncodable( size_t count, size_t bytesPerValue )
{GUCEF_TRACE;
    return count <= (size_t) ( 0xFFFFFFFFu / bytesPerValue );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDataNodeArrays::EncodeUInt8s( const TUInt8Vector& values )
{GUCEF_TRACE;
    if ( values.empty() )
        return CORE::CString::Empty;
    return CORE::Base64Encode( &values[ 0 ], (UInt32) values.size() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDataNodeArrays::EncodeUInt16s( const TUInt16Vector& values )
{GUCEF_TRACE;
    if ( values.empty() )
        return CORE::CString::Empty;
    TUInt8Vector bytes( values.size() * 2 );
    for ( size_t i=0; i<values.size(); ++i )
    {
        bytes[ i*2 ]   = (UInt8) ( values[ i ] & 0xFF );
        bytes[ i*2+1 ] = (UInt8) ( ( values[ i ] >> 8 ) & 0xFF );
    }
    return CORE::Base64Encode( &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDataNodeArrays::EncodeUInt32s( const TUInt32Vector& values )
{GUCEF_TRACE;
    if ( values.empty() )
        return CORE::CString::Empty;
    TUInt8Vector bytes( values.size() * 4 );
    for ( size_t i=0; i<values.size(); ++i )
    {
        const UInt32 v = values[ i ];
        bytes[ i*4 ]   = (UInt8) ( v & 0xFF );
        bytes[ i*4+1 ] = (UInt8) ( ( v >> 8 ) & 0xFF );
        bytes[ i*4+2 ] = (UInt8) ( ( v >> 16 ) & 0xFF );
        bytes[ i*4+3 ] = (UInt8) ( ( v >> 24 ) & 0xFF );
    }
    return CORE::Base64Encode( &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDataNodeArrays::EncodeFloats( const TFloat32Vector& values )
{GUCEF_TRACE;
    TUInt32Vector bits( values.size() );
    for ( size_t i=0; i<values.size(); ++i )
        memcpy( &bits[ i ], &values[ i ], 4 );
    return EncodeUInt32s( bits );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDataNodeArrays::EncodeFloat( Float32 value )
{GUCEF_TRACE;
    TFloat32Vector one( 1, value );
    return EncodeFloats( one );
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::DecodeUInt8s( const CORE::CString& text, TUInt8Vector& values )
{GUCEF_TRACE;
    CORE::CDynamicBuffer bytes;
    values.clear();
    if ( !DecodeBytes( text, bytes ) )
        return false;
    const UInt8* b = static_cast< const UInt8* >( bytes.GetConstBufferPtr() );
    values.assign( b, b + bytes.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::DecodeUInt16s( const CORE::CString& text, TUInt16Vector& values )
{GUCEF_TRACE;
    CORE::CDynamicBuffer bytes;
    values.clear();
    if ( !DecodeBytes( text, bytes ) || 0 != ( bytes.GetDataSize() % 2 ) )
        return false;
    const UInt8* b = static_cast< const UInt8* >( bytes.GetConstBufferPtr() );
    const UInt32 count = bytes.GetDataSize() / 2;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = (UInt16) ( (UInt32) b[ i*2 ] | ( (UInt32) b[ i*2+1 ] << 8 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::DecodeUInt32s( const CORE::CString& text, TUInt32Vector& values )
{GUCEF_TRACE;
    CORE::CDynamicBuffer bytes;
    values.clear();
    if ( !DecodeBytes( text, bytes ) || 0 != ( bytes.GetDataSize() % 4 ) )
        return false;
    const UInt8* b = static_cast< const UInt8* >( bytes.GetConstBufferPtr() );
    const UInt32 count = bytes.GetDataSize() / 4;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = (UInt32) b[ i*4 ] | ( (UInt32) b[ i*4+1 ] << 8 ) | ( (UInt32) b[ i*4+2 ] << 16 ) | ( (UInt32) b[ i*4+3 ] << 24 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::DecodeFloats( const CORE::CString& text, TFloat32Vector& values )
{GUCEF_TRACE;
    TUInt32Vector bits;
    values.clear();
    if ( !DecodeUInt32s( text, bits ) )
        return false;
    values.resize( bits.size() );
    for ( size_t i=0; i<bits.size(); ++i )
        memcpy( &values[ i ], &bits[ i ], 4 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDataNodeArrays::PutUInt8s( CORE::CDataNode& node, const char* name, const TUInt8Vector& values )
{GUCEF_TRACE;
    if ( !values.empty() )
        node.SetAttribute( name, EncodeUInt8s( values ) );
}

/*-------------------------------------------------------------------------*/

void
CDataNodeArrays::PutUInt16s( CORE::CDataNode& node, const char* name, const TUInt16Vector& values )
{GUCEF_TRACE;
    if ( !values.empty() )
        node.SetAttribute( name, EncodeUInt16s( values ) );
}

/*-------------------------------------------------------------------------*/

void
CDataNodeArrays::PutUInt32s( CORE::CDataNode& node, const char* name, const TUInt32Vector& values )
{GUCEF_TRACE;
    if ( !values.empty() )
        node.SetAttribute( name, EncodeUInt32s( values ) );
}

/*-------------------------------------------------------------------------*/

void
CDataNodeArrays::PutFloats( CORE::CDataNode& node, const char* name, const TFloat32Vector& values )
{GUCEF_TRACE;
    if ( !values.empty() )
        node.SetAttribute( name, EncodeFloats( values ) );
}

/*-------------------------------------------------------------------------*/

void
CDataNodeArrays::PutFloat( CORE::CDataNode& node, const char* name, Float32 value )
{GUCEF_TRACE;
    node.SetAttribute( name, EncodeFloat( value ) );
}

/*-------------------------------------------------------------------------*/

void
CDataNodeArrays::PutStrings( CORE::CDataNode& node, const char* name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        list->AddValueAsChild( values[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::GetUInt8s( const CORE::CDataNode& node, const char* name, TUInt8Vector& values, CORE::CString& problem )
{GUCEF_TRACE;
    if ( DecodeUInt8s( node.GetAttributeValueOrChildValueByName( name ).AsString(), values ) )
        return true;
    problem = CORE::CString( "\"" ) + name + "\" is not base64 of little-endian UInt8 values";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::GetUInt16s( const CORE::CDataNode& node, const char* name, TUInt16Vector& values, CORE::CString& problem )
{GUCEF_TRACE;
    if ( DecodeUInt16s( node.GetAttributeValueOrChildValueByName( name ).AsString(), values ) )
        return true;
    problem = CORE::CString( "\"" ) + name + "\" is not base64 of little-endian UInt16 values";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::GetUInt32s( const CORE::CDataNode& node, const char* name, TUInt32Vector& values, CORE::CString& problem )
{GUCEF_TRACE;
    if ( DecodeUInt32s( node.GetAttributeValueOrChildValueByName( name ).AsString(), values ) )
        return true;
    problem = CORE::CString( "\"" ) + name + "\" is not base64 of little-endian UInt32 values";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::GetFloats( const CORE::CDataNode& node, const char* name, TFloat32Vector& values, CORE::CString& problem )
{GUCEF_TRACE;
    if ( DecodeFloats( node.GetAttributeValueOrChildValueByName( name ).AsString(), values ) )
        return true;
    problem = CORE::CString( "\"" ) + name + "\" is not base64 of little-endian Float32 values";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::GetFloat( const CORE::CDataNode& node, const char* name, Float32& value, CORE::CString& problem )
{GUCEF_TRACE;
    TFloat32Vector one;
    const CORE::CVariant text = node.GetAttributeValueOrChildValueByName( name );
    if ( text.IsNULLOrEmpty() )
        return true;                                                    // absent: the default stays
    if ( !DecodeFloats( text.AsString(), one ) || 1 != one.size() )
    {
        problem = CORE::CString( "\"" ) + name + "\" is not base64 of one little-endian Float32 value";
        return false;
    }
    value = one[ 0 ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDataNodeArrays::GetStrings( const CORE::CDataNode& node, const char* name, CORE::CString::StringVector& values )
{GUCEF_TRACE;
    values.clear();
    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list )
        return;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        values.push_back( entry->GetValue().AsString() );
}

/*-------------------------------------------------------------------------*/

bool
CDataNodeArrays::CheckEncoding( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;
    const CORE::CString encoding = node.GetAttributeValueOrChildValueByName( "encoding" ).AsString( CORE::CString( Encoding ) );
    if ( encoding == CORE::CString( Encoding ) )
        return true;
    problem = "unknown encoding \"" + encoding + "\"";
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
