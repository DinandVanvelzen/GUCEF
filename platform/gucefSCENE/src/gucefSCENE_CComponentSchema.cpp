/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefSCENE_CComponentSchema.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CComponentRegistry                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

TComponentTypeId
CComponentRegistry::ComputeTypeId( const char* typeName )
{
    if ( GUCEF_NULL == typeName )
        return 0U;

    /* Deterministic 32-bit FNV-1a */
    UInt32 hash = 2166136261U;
    for ( const unsigned char* p = reinterpret_cast< const unsigned char* >( typeName ); *p != 0; ++p )
    {
        hash ^= static_cast< UInt32 >( *p );
        hash *= 16777619U;
    }
    return ( 0U == hash ) ? 1U : hash;
}

CComponentRegistry::CComponentRegistry( void )
    : m_lock()
    , m_types()
{
}

CComponentRegistry::~CComponentRegistry()
{
}

TSceneResult
CComponentRegistry::RegisterType( const SComponentTypeDesc& desc )
{
    if ( desc.name.IsNULLOrEmpty() || desc.byteSize == 0U )
        return SCENERESULT_INVALID_ARGUMENT;

    SComponentTypeDesc copy = desc;
    if ( 0U == copy.typeId )
        copy.typeId = ComputeTypeId( copy.name.C_String() );

    MT::CScopeMutex lock( m_lock );
    for ( size_t i = 0U; i < m_types.size(); ++i )
    {
        if ( m_types[ i ].typeId == copy.typeId )
        {
            if ( m_types[ i ].name == copy.name )
                return SCENERESULT_ALREADY_EXISTS;
            /* Collision check */
            return SCENERESULT_INVALID_ARGUMENT;
        }
    }

    m_types.push_back( copy );
    return SCENERESULT_SUCCESS;
}

bool
CComponentRegistry::IsRegistered( TComponentTypeId typeId ) const
{
    return GUCEF_NULL != FindById( typeId );
}

const SComponentTypeDesc*
CComponentRegistry::FindById( TComponentTypeId typeId ) const
{
    MT::CScopeMutex lock( m_lock );
    for ( size_t i = 0U; i < m_types.size(); ++i )
    {
        if ( m_types[ i ].typeId == typeId )
            return &m_types[ i ];
    }
    return GUCEF_NULL;
}

const SComponentTypeDesc*
CComponentRegistry::FindByName( const char* typeName ) const
{
    if ( GUCEF_NULL == typeName )
        return GUCEF_NULL;
    return FindById( ComputeTypeId( typeName ) );
}

UInt32
CComponentRegistry::GetRegisteredTypeCount( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return static_cast< UInt32 >( m_types.size() );
}

const SComponentTypeDesc*
CComponentRegistry::GetTypeAt( UInt32 index ) const
{
    MT::CScopeMutex lock( m_lock );
    if ( index >= m_types.size() )
        return GUCEF_NULL;
    return &m_types[ index ];
}

void
CComponentRegistry::Clear( void )
{
    MT::CScopeMutex lock( m_lock );
    m_types.clear();
}

bool
CComponentRegistry::ReadFieldToNode( TComponentTypeId typeId, const void* componentMem, const char* fieldName, CORE::CDataNode& outNode ) const
{
    if ( GUCEF_NULL == componentMem || GUCEF_NULL == fieldName )
        return false;
    const SComponentTypeDesc* desc = FindById( typeId );
    if ( GUCEF_NULL == desc )
        return false;

    const UInt8* base = static_cast< const UInt8* >( componentMem );
    for ( size_t i = 0U; i < desc->fields.size(); ++i )
    {
        const SComponentFieldDesc& f = desc->fields[ i ];
        if ( f.name == fieldName )
        {
            const UInt8* ptr = base + f.byteOffset;
            outNode.SetName( f.name );
            switch ( f.fieldType )
            {
                case SCENEFIELD_BOOL:    outNode.SetValue( CORE::CVariant( *reinterpret_cast< const bool* >( ptr ) ) ); return true;
                case SCENEFIELD_INT32:   outNode.SetValue( CORE::CVariant( *reinterpret_cast< const Int32* >( ptr ) ) ); return true;
                case SCENEFIELD_UINT32:  outNode.SetValue( CORE::CVariant( *reinterpret_cast< const UInt32* >( ptr ) ) ); return true;
                case SCENEFIELD_INT64:   outNode.SetValue( CORE::CVariant( *reinterpret_cast< const Int64* >( ptr ) ) ); return true;
                case SCENEFIELD_UINT64:  outNode.SetValue( CORE::CVariant( *reinterpret_cast< const UInt64* >( ptr ) ) ); return true;
                case SCENEFIELD_FLOAT32: outNode.SetValue( CORE::CVariant( *reinterpret_cast< const Float32* >( ptr ) ) ); return true;
                case SCENEFIELD_FLOAT64: outNode.SetValue( CORE::CVariant( *reinterpret_cast< const Float64* >( ptr ) ) ); return true;
                case SCENEFIELD_STRING:  outNode.SetValue( CORE::CVariant( *reinterpret_cast< const CORE::CString* >( ptr ) ) ); return true;
                case SCENEFIELD_ENTITY_REF:
                {
                    const SEntityId id = *reinterpret_cast< const SEntityId* >( ptr );
                    outNode.SetValue( CORE::CVariant( id.ToPackedUInt64() ) );
                    return true;
                }
                case SCENEFIELD_VEC3_F32:
                {
                    const Float32* v = reinterpret_cast< const Float32* >( ptr );
                    outNode.SetAttribute( "x", CORE::CVariant( v[ 0 ] ) );
                    outNode.SetAttribute( "y", CORE::CVariant( v[ 1 ] ) );
                    outNode.SetAttribute( "z", CORE::CVariant( v[ 2 ] ) );
                    return true;
                }
                case SCENEFIELD_VEC3_F64:
                {
                    const Float64* v = reinterpret_cast< const Float64* >( ptr );
                    outNode.SetAttribute( "x", CORE::CVariant( v[ 0 ] ) );
                    outNode.SetAttribute( "y", CORE::CVariant( v[ 1 ] ) );
                    outNode.SetAttribute( "z", CORE::CVariant( v[ 2 ] ) );
                    return true;
                }
                case SCENEFIELD_QUAT_F32:
                {
                    const Float32* q = reinterpret_cast< const Float32* >( ptr );
                    outNode.SetAttribute( "x", CORE::CVariant( q[ 0 ] ) );
                    outNode.SetAttribute( "y", CORE::CVariant( q[ 1 ] ) );
                    outNode.SetAttribute( "z", CORE::CVariant( q[ 2 ] ) );
                    outNode.SetAttribute( "w", CORE::CVariant( q[ 3 ] ) );
                    return true;
                }
                case SCENEFIELD_QUAT_F64:
                {
                    const Float64* q = reinterpret_cast< const Float64* >( ptr );
                    outNode.SetAttribute( "x", CORE::CVariant( q[ 0 ] ) );
                    outNode.SetAttribute( "y", CORE::CVariant( q[ 1 ] ) );
                    outNode.SetAttribute( "z", CORE::CVariant( q[ 2 ] ) );
                    outNode.SetAttribute( "w", CORE::CVariant( q[ 3 ] ) );
                    return true;
                }
                default:
                    return false;
            }
        }
    }
    return false;
}

bool
CComponentRegistry::WriteFieldFromNode( TComponentTypeId typeId, void* componentMem, const char* fieldName, const CORE::CDataNode& inNode ) const
{
    if ( GUCEF_NULL == componentMem || GUCEF_NULL == fieldName )
        return false;
    const SComponentTypeDesc* desc = FindById( typeId );
    if ( GUCEF_NULL == desc )
        return false;

    UInt8* base = static_cast< UInt8* >( componentMem );
    for ( size_t i = 0U; i < desc->fields.size(); ++i )
    {
        const SComponentFieldDesc& f = desc->fields[ i ];
        if ( f.name == fieldName )
        {
            UInt8* ptr = base + f.byteOffset;
            switch ( f.fieldType )
            {
                case SCENEFIELD_BOOL:    *reinterpret_cast< bool* >( ptr )    = inNode.GetValue().AsBool(); return true;
                case SCENEFIELD_INT32:   *reinterpret_cast< Int32* >( ptr )   = inNode.GetValue().AsInt32(); return true;
                case SCENEFIELD_UINT32:  *reinterpret_cast< UInt32* >( ptr )  = inNode.GetValue().AsUInt32(); return true;
                case SCENEFIELD_INT64:   *reinterpret_cast< Int64* >( ptr )   = inNode.GetValue().AsInt64(); return true;
                case SCENEFIELD_UINT64:  *reinterpret_cast< UInt64* >( ptr )  = inNode.GetValue().AsUInt64(); return true;
                case SCENEFIELD_FLOAT32: *reinterpret_cast< Float32* >( ptr ) = inNode.GetValue().AsFloat32(); return true;
                case SCENEFIELD_FLOAT64: *reinterpret_cast< Float64* >( ptr ) = inNode.GetValue().AsFloat64(); return true;
                case SCENEFIELD_STRING:  *reinterpret_cast< CORE::CString* >( ptr ) = inNode.GetValue().AsString(); return true;
                case SCENEFIELD_ENTITY_REF:
                {
                    *reinterpret_cast< SEntityId* >( ptr ) = SEntityId::FromPackedUInt64( inNode.GetValue().AsUInt64() );
                    return true;
                }
                case SCENEFIELD_VEC3_F32:
                {
                    Float32* v = reinterpret_cast< Float32* >( ptr );
                    v[ 0 ] = inNode.GetAttributeValueOrChildValueByName( "x" ).AsFloat32();
                    v[ 1 ] = inNode.GetAttributeValueOrChildValueByName( "y" ).AsFloat32();
                    v[ 2 ] = inNode.GetAttributeValueOrChildValueByName( "z" ).AsFloat32();
                    return true;
                }
                case SCENEFIELD_VEC3_F64:
                {
                    Float64* v = reinterpret_cast< Float64* >( ptr );
                    v[ 0 ] = inNode.GetAttributeValueOrChildValueByName( "x" ).AsFloat64();
                    v[ 1 ] = inNode.GetAttributeValueOrChildValueByName( "y" ).AsFloat64();
                    v[ 2 ] = inNode.GetAttributeValueOrChildValueByName( "z" ).AsFloat64();
                    return true;
                }
                case SCENEFIELD_QUAT_F32:
                {
                    Float32* q = reinterpret_cast< Float32* >( ptr );
                    q[ 0 ] = inNode.GetAttributeValueOrChildValueByName( "x" ).AsFloat32();
                    q[ 1 ] = inNode.GetAttributeValueOrChildValueByName( "y" ).AsFloat32();
                    q[ 2 ] = inNode.GetAttributeValueOrChildValueByName( "z" ).AsFloat32();
                    q[ 3 ] = inNode.GetAttributeValueOrChildValueByName( "w" ).AsFloat32();
                    return true;
                }
                case SCENEFIELD_QUAT_F64:
                {
                    Float64* q = reinterpret_cast< Float64* >( ptr );
                    q[ 0 ] = inNode.GetAttributeValueOrChildValueByName( "x" ).AsFloat64();
                    q[ 1 ] = inNode.GetAttributeValueOrChildValueByName( "y" ).AsFloat64();
                    q[ 2 ] = inNode.GetAttributeValueOrChildValueByName( "z" ).AsFloat64();
                    q[ 3 ] = inNode.GetAttributeValueOrChildValueByName( "w" ).AsFloat64();
                    return true;
                }
                default:
                    return false;
            }
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */
