/*
 *  assetpluginUNREAL: The values of a Niagara parameter store (FNiagaraParameterStore) as read from the properties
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

#include <cstring>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

#include "assetpluginUNREAL_CUnrealNiagaraParameterStore.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The bytes of an array property of bytes: its elements, or its packed block */
void
GetByteArray( const CORE::CDataNode* array, GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    bytes.clear();
    if ( GUCEF_NULL == array )
        return;
    if ( array->GetAttributeValue( "packed" ).AsBool( false, true ) )
    {
        const CORE::CVariant& value = array->GetValue();
        const UInt8* data = static_cast< const UInt8* >( value.AsVoidPtr() );
        const UInt32 size = value.ByteSize( false );
        if ( GUCEF_NULL != data )
            bytes.assign( data, data + size );
        return;
    }
    for ( const CORE::CDataNode* element = array->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
        bytes.push_back( (UInt8) element->GetValue().AsUInt32( 0, true ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealNiagaraParameterStore::SParameter::SParameter( void )
    : name()
    , typeName()
    , offset( -1 )
    , dataInterface( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraParameterStore::CUnrealNiagaraParameterStore( void )
    : m_parameters()
    , m_storeOfParameter()
    , m_stores()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraParameterStore::Read( const CORE::CDataNode& store )
{GUCEF_TRACE;

    const CORE::CDataNode* sorted = store.FindChild( "SortedParameterOffsets" );
    if ( GUCEF_NULL == sorted || GUCEF_NULL == sorted->GetFirstChild() )
        return false;

    SStore values;
    GetByteArray( store.FindChild( "ParameterData" ), values.bytes );
    const CORE::CDataNode* interfaces = store.FindChild( "DataInterfaces" );
    if ( GUCEF_NULL != interfaces )
        for ( const CORE::CDataNode* element = interfaces->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
        {
            const CUnrealPackageIndex index( element->GetValue().AsInt32( 0, true ) );
            values.dataInterfaces.push_back( index.IsExport() ? (Int32) index.ToExportIndex() : -1 );
        }
    const UInt32 storeIndex = (UInt32) m_stores.size();
    m_stores.push_back( values );

    for ( const CORE::CDataNode* element = sorted->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
    {
        SParameter parameter;
        parameter.name = element->GetAttributeValue( "name" ).AsString( CORE::CString::Empty, true );
        parameter.typeName = element->GetAttributeValue( "typeName" ).AsString( CORE::CString::Empty, true );
        parameter.offset = element->GetAttributeValue( "offset" ).AsInt32( -1, true );
        if ( 0 == parameter.typeName.HasSubstr( "NiagaraDataInterface" ) && parameter.offset >= 0 && (size_t) parameter.offset < values.dataInterfaces.size() )
            parameter.dataInterface = values.dataInterfaces[ (size_t) parameter.offset ];
        if ( parameter.name.IsNULLOrEmpty() )
            continue;
        m_parameters.push_back( parameter );
        m_storeOfParameter.push_back( storeIndex );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CUnrealNiagaraParameterStore::TParameterVector&
CUnrealNiagaraParameterStore::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

const CUnrealNiagaraParameterStore::SParameter*
CUnrealNiagaraParameterStore::Find( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t p=0; p<m_parameters.size(); ++p )
        if ( m_parameters[ p ].name == name )
            return &m_parameters[ p ];
    // names (FName) compare without case
    for ( size_t p=0; p<m_parameters.size(); ++p )
        if ( m_parameters[ p ].name.Equals( name, false ) )
            return &m_parameters[ p ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealNiagaraParameterStore::GetComponentCount( const CORE::CString& typeName )
{GUCEF_TRACE;

    if ( "NiagaraFloat" == typeName || "NiagaraInt32" == typeName || "NiagaraBool" == typeName || "NiagaraHalf" == typeName )
        return 1;
    if ( "Vector2f" == typeName || "Vector2D" == typeName )
        return 2;
    if ( "Vector3f" == typeName || "Vector" == typeName || "NiagaraPosition" == typeName )
        return 3;
    if ( "Vector4f" == typeName || "Vector4" == typeName || "LinearColor" == typeName || "Quat4f" == typeName || "Quat" == typeName )
        return 4;
    if ( 0 == typeName.HasSubstr( "ENiagara" ) || 0 == typeName.HasSubstr( "E" ) )
        return 1;       // enumerations are int32
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraParameterStore::GetFloats( const CORE::CString& name, UInt32 count, Float32* values ) const
{GUCEF_TRACE;

    const SParameter* found = Find( name );
    for ( size_t p=0; p<m_parameters.size(); ++p )
    {
        const SParameter& parameter = m_parameters[ p ];
        if ( &parameter != found )
            continue;
        const UInt32 components = GetComponentCount( parameter.typeName );
        if ( 0 == components || parameter.dataInterface >= 0 || parameter.offset < 0 )
            return false;
        const SStore& store = m_stores[ m_storeOfParameter[ p ] ];
        if ( (size_t) parameter.offset + components * 4 > store.bytes.size() )
            return false;
        const UInt8* data = &store.bytes[ (size_t) parameter.offset ];
        const bool isInt = "NiagaraInt32" == parameter.typeName || ( 1 == components && "NiagaraFloat" != parameter.typeName && "NiagaraHalf" != parameter.typeName && "NiagaraBool" != parameter.typeName );
        for ( UInt32 c=0; c<count; ++c )
        {
            const UInt32 from = c < components ? c : components - 1;
            if ( "NiagaraBool" == parameter.typeName )
            {
                Int32 raw = 0;
                std::memcpy( &raw, data, 4 );
                values[ c ] = 0 != raw ? 1.0f : 0.0f;
            }
            else
            if ( isInt )
            {
                Int32 raw = 0;
                std::memcpy( &raw, data + from * 4, 4 );
                values[ c ] = (Float32) raw;
            }
            else
                std::memcpy( &values[ c ], data + from * 4, 4 );
        }
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraParameterStore::GetFloatArray( const CORE::CDataNode* array, GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    values.clear();
    if ( GUCEF_NULL == array )
        return false;
    if ( array->GetAttributeValue( "packed" ).AsBool( false, true ) )
    {
        const CORE::CVariant& value = array->GetValue();
        const UInt8* data = static_cast< const UInt8* >( value.AsVoidPtr() );
        const UInt32 size = value.ByteSize( false );
        if ( GUCEF_NULL == data || 4 != array->GetAttributeValue( "elementBytes" ).AsUInt32( 0, true ) )
            return false;
        values.resize( size / 4 );
        if ( !values.empty() )
            std::memcpy( &values[ 0 ], data, values.size() * 4 );
        return true;
    }
    for ( const CORE::CDataNode* element = array->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
        values.push_back( element->GetValue().AsFloat32( 0.0f, true ) );
    return true;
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
