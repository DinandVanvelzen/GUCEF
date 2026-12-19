/*
 *  assetpluginUNREAL: Typed access to a property tree by name path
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealObjectProperties::CUnrealObjectProperties( const CORE::CDataNode& root )
    : m_root( &root )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnrealObjectProperties::Find( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = m_root;
    if ( path.IsNULLOrEmpty() )
        return node;
    const CORE::CString::StringVector parts = path.ParseElements( '/', false );
    for ( size_t i=0; i<parts.size() && GUCEF_NULL != node; ++i )
        node = node->FindChild( parts[ i ] );
    return node;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealObjectProperties::Has( const CORE::CString& path ) const
{GUCEF_TRACE;

    return GUCEF_NULL != Find( path );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealObjectProperties::GetBool( const CORE::CString& path, bool defaultValue ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = Find( path );
    return GUCEF_NULL == node ? defaultValue : node->GetValue().AsBool( defaultValue );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealObjectProperties::GetInt32( const CORE::CString& path, Int32 defaultValue ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = Find( path );
    return GUCEF_NULL == node ? defaultValue : node->GetValue().AsInt32( defaultValue );
}

/*-------------------------------------------------------------------------*/

Int64
CUnrealObjectProperties::GetInt64( const CORE::CString& path, Int64 defaultValue ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = Find( path );
    return GUCEF_NULL == node ? defaultValue : node->GetValue().AsInt64( defaultValue );
}

/*-------------------------------------------------------------------------*/

Float64
CUnrealObjectProperties::GetDouble( const CORE::CString& path, Float64 defaultValue ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = Find( path );
    return GUCEF_NULL == node ? defaultValue : node->GetValue().AsFloat64( defaultValue );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealObjectProperties::GetString( const CORE::CString& path, const CORE::CString& defaultValue ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = Find( path );
    if ( GUCEF_NULL == node )
        return defaultValue;
    const CORE::CDataNode::TKeyValuePair* resolved = node->GetAttribute( "path" );
    if ( GUCEF_NULL != resolved )
        return resolved->second.AsString( defaultValue );
    return node->GetValue().AsString( defaultValue );
}

/*-------------------------------------------------------------------------*/

Float64
CUnrealObjectProperties::GetComponent( const CORE::CString& path, const char* component, Float64 defaultValue ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = Find( path );
    if ( GUCEF_NULL == node )
        return defaultValue;
    const CORE::CDataNode::TKeyValuePair* attribute = node->GetAttribute( CORE::CString( component ) );
    return GUCEF_NULL == attribute ? defaultValue : attribute->second.AsFloat64( defaultValue );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealObjectProperties::GetCount( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = Find( path );
    if ( GUCEF_NULL == node )
        return 0;
    const CORE::CDataNode::TKeyValuePair* packed = node->GetAttribute( "count" );
    if ( GUCEF_NULL != packed && node->GetAttributeValue( "packed" ).AsBool() )
        return packed->second.AsUInt32();
    return node->GetNrOfDirectChildNodes();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealObjectProperties::GetInt32List( const CORE::CString& path, GUCEF::vector< Int32 >& values ) const
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* array = Find( path );
    if ( GUCEF_NULL == array )
        return true;
    if ( !array->GetAttributeValue( "packed" ).AsBool( false, true ) )
    {
        for ( const CORE::CDataNode* element = array->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
            values.push_back( element->GetValue().AsInt32( 0, true ) );
        return true;
    }

    const UInt32 count = array->GetAttributeValue( "count" ).AsUInt32( 0, true );
    const UInt32 elementBytes = array->GetAttributeValue( "elementBytes" ).AsUInt32( 0, true );
    const CORE::CVariant& block = array->GetValue();
    const UInt8* data = static_cast< const UInt8* >( block.AsVoidPtr() );
    const UInt32 size = block.ByteSize( false );
    if ( 0 == count )
        return true;
    if ( GUCEF_NULL == data || ( 1 != elementBytes && 2 != elementBytes && 4 != elementBytes && 8 != elementBytes ) || (UInt64) count * elementBytes > size )
        return false;
    values.reserve( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt8* at = data + (size_t) i * elementBytes;
        Int64 value = 0;
        switch ( elementBytes )
        {
            case 1: value = (Int8) at[ 0 ]; break;
            case 2: { Int16 v = 0; memcpy( &v, at, 2 ); value = v; break; }
            case 4: { Int32 v = 0; memcpy( &v, at, 4 ); value = v; break; }
            default: { Int64 v = 0; memcpy( &v, at, 8 ); value = v; break; }
        }
        values.push_back( (Int32) value );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnrealObjectProperties::FindStaticArrayElement( const CORE::CDataNode& parent, const CORE::CString& name, UInt32 index )
{GUCEF_TRACE;

    for ( const CORE::CDataNode* child = parent.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
    {
        if ( child->GetName() == name && child->GetAttributeValue( "index" ).AsUInt32( 0, true ) == index )
            return child;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealObjectProperties::GetType( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CORE::CDataNode* node = Find( path );
    if ( GUCEF_NULL == node )
        return CORE::CString();
    return node->GetAttributeValue( "type" ).AsString();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
