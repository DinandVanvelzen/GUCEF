/*
 *  assetpluginUNREAL: a managed array collection of Chaos (FManagedArrayCollection): groups of arrays keyed by name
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMANAGEDARRAYCOLLECTION_H
#include "assetpluginUNREAL_CUnrealManagedArrayCollection.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMANAGEDARRAYCOLLECTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMANAGEDARRAYCOLLECTION_H ? */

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

/** The little endian 32 bit word at 'bytes' */
static UInt32
LoadUInt32( const UInt8* bytes )
{
    return (UInt32) bytes[ 0 ] | ( (UInt32) bytes[ 1 ] << 8 ) | ( (UInt32) bytes[ 2 ] << 16 ) | ( (UInt32) bytes[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

static Float32
LoadFloat32( const UInt8* bytes )
{
    const UInt32 word = LoadUInt32( bytes );
    Float32 value = 0.0f;
    memcpy( &value, &word, sizeof( value ) );
    return value;
}

/*-------------------------------------------------------------------------*/

/** The attribute group and name as text for messages */
static CORE::CString
AttributeText( const CUnrealManagedArrayCollection::CAttribute& attribute )
{
    return attribute.GetGroup() + "." + attribute.GetName();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealManagedArrayCollection::CAttribute::CAttribute( void )
    : m_group()
    , m_name()
    , m_dependency()
    , m_type( 0 )
    , m_count( 0 )
    , m_elementSize( 0 )
    , m_isArrayOfArrays( false )
    , m_data()
    , m_starts()
    , m_strings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealManagedArrayCollection::CAttribute::GetGroup( void ) const
{GUCEF_TRACE;

    return m_group;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealManagedArrayCollection::CAttribute::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealManagedArrayCollection::CAttribute::GetDependency( void ) const
{GUCEF_TRACE;

    return m_dependency;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealManagedArrayCollection::CAttribute::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealManagedArrayCollection::CAttribute::GetCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealManagedArrayCollection::CAttribute::GetElementSize( void ) const
{GUCEF_TRACE;

    return m_elementSize;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealManagedArrayCollection::CAttribute::IsArrayOfArrays( void ) const
{GUCEF_TRACE;

    return m_isArrayOfArrays;
}

/*-------------------------------------------------------------------------*/

const CUnrealManagedArrayCollection::TUInt8Vector&
CUnrealManagedArrayCollection::CAttribute::GetData( void ) const
{GUCEF_TRACE;

    return m_data;
}

/*-------------------------------------------------------------------------*/

const CUnrealManagedArrayCollection::TUInt32Vector&
CUnrealManagedArrayCollection::CAttribute::GetStarts( void ) const
{GUCEF_TRACE;

    return m_starts;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealManagedArrayCollection::CAttribute::GetStrings( void ) const
{GUCEF_TRACE;

    return m_strings;
}

/*-------------------------------------------------------------------------*/

CUnrealManagedArrayCollection::CUnrealManagedArrayCollection( void )
    : m_version( 0 )
    , m_groupNames()
    , m_groupSizes()
    , m_attributes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealManagedArrayCollection::Clear( void )
{GUCEF_TRACE;

    m_version = 0;
    m_groupNames.clear();
    m_groupSizes.clear();
    m_attributes.clear();
}

/*-------------------------------------------------------------------------*/

CUnrealManagedArrayCollection::EStorage
CUnrealManagedArrayCollection::GetStorage( Int32 type, UInt32& valueSize )
{GUCEF_TRACE;

    switch ( type )
    {
        case 1: valueSize = 12; return STORAGE_BULK;
        case 2: valueSize = 12; return STORAGE_BULK;
        case 3: valueSize = 8; return STORAGE_BULK;
        case 5: valueSize = 4; return STORAGE_BULK;
        case 6: valueSize = 1; return STORAGE_BULK;
        case 9: valueSize = 4; return STORAGE_BULK;
        case 10: valueSize = 16; return STORAGE_BULK;
        case 15: valueSize = 16; return STORAGE_BULK;
        case 16: valueSize = 1; return STORAGE_BULK;
        case 35: valueSize = 8; return STORAGE_BULK;
        case 50: valueSize = 8; return STORAGE_BULK;
        case 4: valueSize = 16; return STORAGE_PLAIN;
        case 53: valueSize = 8; return STORAGE_PLAIN;
        case 54: valueSize = 4; return STORAGE_PLAIN;
        case 8: valueSize = 0; return STORAGE_STRINGS;
        case 14: valueSize = 4; return STORAGE_ARRAYS;
        case 31: valueSize = 8; return STORAGE_ARRAYS;
        case 37: valueSize = 4; return STORAGE_ARRAYS;
        case 38: valueSize = 4; return STORAGE_ARRAYS;
        case 40: valueSize = 12; return STORAGE_ARRAYS;
        default: valueSize = 0; return STORAGE_UNKNOWN;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealManagedArrayCollection::ReadArray( CUnrealArchiveReader& reader, const CUnrealNameTable& names, const CUnrealSoftObjectPath::TSoftObjectPathVector& softPaths, CAttribute& attribute, CORE::CString& error )
{GUCEF_TRACE;

    UInt32 valueSize = 0;
    const EStorage storage = GetStorage( attribute.m_type, valueSize );
    attribute.m_elementSize = valueSize;
    if ( STORAGE_BULK == storage )
    {
        const Int32 elementSize = reader.ReadInt32();
        const Int32 count = reader.ReadInt32();
        if ( reader.HasError() || count < 0 || elementSize != (Int32) valueSize )
        {
            error = "The array " + AttributeText( attribute ) + " of type " + CORE::Int32ToString( attribute.m_type ) + " has element size " + CORE::Int32ToString( elementSize ) +
                    " (expected " + CORE::UInt32ToString( valueSize ) + ") or a damaged count";
            return false;
        }
        if ( !reader.CheckCount( (UInt64) count, valueSize, "managed array values" ) )
        {
            error = reader.GetError();
            return false;
        }
        attribute.m_count = (UInt32) count;
        attribute.m_data.resize( (size_t) count * valueSize );
        if ( count > 0 && !reader.Read( &attribute.m_data[ 0 ], attribute.m_data.size() ) )
        {
            error = reader.GetError();
            return false;
        }
        return true;
    }
    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() || count < 0 )
    {
        error = "The array " + AttributeText( attribute ) + " has a damaged count";
        return false;
    }
    attribute.m_count = (UInt32) count;
    if ( STORAGE_UNKNOWN == storage )
    {
        if ( 0 == count )
            return true;
        error = "The array " + AttributeText( attribute ) + " has the type " + CORE::Int32ToString( attribute.m_type ) + ", whose layout is not known, with " + CORE::Int32ToString( count ) + " elements";
        return false;
    }
    if ( STORAGE_PLAIN == storage )
    {
        if ( !reader.CheckCount( (UInt64) count, valueSize, "managed array values" ) )
        {
            error = reader.GetError();
            return false;
        }
        if ( 53 == attribute.m_type || 54 == attribute.m_type )
        {
            attribute.m_strings.reserve( (size_t) count );
            for ( Int32 i=0; i<count; ++i )
            {
                CORE::CString text;
                if ( 53 == attribute.m_type )
                {
                    if ( !names.ReadName( reader, text ) )
                    {
                        error = "The name " + CORE::Int32ToString( i ) + " of " + AttributeText( attribute ) + " cannot be read: " + reader.GetError();
                        return false;
                    }
                }
                else
                {
                    const Int32 index = reader.ReadInt32();
                    if ( reader.HasError() || index < -1 || index >= (Int32) softPaths.size() )
                    {
                        error = "The soft object path " + CORE::Int32ToString( i ) + " of " + AttributeText( attribute ) + " has the index " + CORE::Int32ToString( index ) +
                                " outside the " + CORE::UInt64ToString( softPaths.size() ) + " paths of the package";
                        return false;
                    }
                    if ( index >= 0 )
                        text = softPaths[ (size_t) index ].ToString();
                }
                attribute.m_strings.push_back( text );
            }
            return true;
        }
        attribute.m_data.resize( (size_t) count * valueSize );
        if ( count > 0 && !reader.Read( &attribute.m_data[ 0 ], attribute.m_data.size() ) )
        {
            error = reader.GetError();
            return false;
        }
        return true;
    }
    if ( STORAGE_STRINGS == storage )
    {
        if ( !reader.CheckCount( (UInt64) count, 4, "managed array strings" ) )
        {
            error = reader.GetError();
            return false;
        }
        attribute.m_strings.reserve( (size_t) count );
        for ( Int32 i=0; i<count; ++i )
        {
            CORE::CString text;
            if ( !reader.ReadString( text ) )
            {
                error = "The string " + CORE::Int32ToString( i ) + " of " + AttributeText( attribute ) + " cannot be read: " + reader.GetError();
                return false;
            }
            attribute.m_strings.push_back( text );
        }
        return true;
    }

    // arrays of arrays
    if ( !reader.CheckCount( (UInt64) count, 4, "managed array arrays" ) )
    {
        error = reader.GetError();
        return false;
    }
    attribute.m_isArrayOfArrays = true;
    attribute.m_starts.reserve( (size_t) count + 1 );
    attribute.m_starts.push_back( 0 );
    for ( Int32 i=0; i<count; ++i )
    {
        const Int32 inner = reader.ReadInt32();
        if ( reader.HasError() || inner < 0 || !reader.CheckCount( (UInt64) inner, valueSize, "managed array inner values" ) )
        {
            error = "The element " + CORE::Int32ToString( i ) + " of " + AttributeText( attribute ) + " has a damaged count";
            return false;
        }
        const size_t offset = attribute.m_data.size();
        attribute.m_data.resize( offset + (size_t) inner * valueSize );
        if ( inner > 0 && !reader.Read( &attribute.m_data[ offset ], (UInt64) inner * valueSize ) )
        {
            error = reader.GetError();
            return false;
        }
        attribute.m_starts.push_back( attribute.m_starts.back() + (UInt32) inner );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealManagedArrayCollection::Read( CUnrealArchiveReader& reader, const CUnrealNameTable& names, const CUnrealSoftObjectPath::TSoftObjectPathVector& softPaths, CORE::CString& error )
{GUCEF_TRACE;

    Clear();
    m_version = reader.ReadInt32();
    const Int32 groupCount = reader.ReadInt32();
    if ( reader.HasError() || m_version < 0 || groupCount < 0 || !reader.CheckCount( (UInt64) groupCount, 16, "managed array groups" ) )
    {
        error = "The managed array collection starts with the version " + CORE::Int32ToString( m_version ) + " and " + CORE::Int32ToString( groupCount ) + " groups: not a collection";
        return false;
    }
    for ( Int32 g=0; g<groupCount; ++g )
    {
        CORE::CString groupName;
        if ( !names.ReadName( reader, groupName ) )
        {
            error = "The name of group " + CORE::Int32ToString( g ) + " of the managed array collection cannot be read";
            return false;
        }
        reader.ReadInt32();                         // the version of the group info
        const Int32 size = reader.ReadInt32();
        if ( reader.HasError() || size < 0 )
        {
            error = "The group " + groupName + " of the managed array collection has a damaged size";
            return false;
        }
        m_groupNames.push_back( groupName );
        m_groupSizes.push_back( (UInt32) size );
    }
    const Int32 attributeCount = reader.ReadInt32();
    if ( reader.HasError() || attributeCount < 0 || !reader.CheckCount( (UInt64) attributeCount, 36, "managed array attributes" ) )
    {
        error = "The managed array collection has a damaged attribute count";
        return false;
    }
    m_attributes.reserve( (size_t) attributeCount );
    for ( Int32 a=0; a<attributeCount; ++a )
    {
        CAttribute attribute;
        if ( !names.ReadName( reader, attribute.m_name ) || !names.ReadName( reader, attribute.m_group ) )
        {
            error = "The key of attribute " + CORE::Int32ToString( a ) + " of the managed array collection cannot be read";
            return false;
        }
        reader.ReadInt32();                         // the version of the value
        attribute.m_type = reader.ReadInt32();
        if ( !names.ReadName( reader, attribute.m_dependency ) )
        {
            error = "The group dependency of " + AttributeText( attribute ) + " cannot be read";
            return false;
        }
        if ( "None" == attribute.m_dependency )
            attribute.m_dependency = CORE::CString::Empty;
        const UInt32 saved = reader.ReadUInt32();
        if ( reader.HasError() )
        {
            error = "The attribute " + AttributeText( attribute ) + " is truncated";
            return false;
        }
        if ( 0 != saved )
        {
            reader.ReadInt32();                     // the version of the array
            if ( !ReadArray( reader, names, softPaths, attribute, error ) )
                return false;
        }
        m_attributes.push_back( attribute );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealManagedArrayCollection::GetVersion( void ) const
{GUCEF_TRACE;

    return m_version;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealManagedArrayCollection::GetGroupSize( const CORE::CString& group ) const
{GUCEF_TRACE;

    for ( size_t g=0; g<m_groupNames.size(); ++g )
        if ( m_groupNames[ g ] == group )
            return m_groupSizes[ g ];
    return 0;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CUnrealManagedArrayCollection::GetGroups( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector groups;
    for ( size_t g=0; g<m_groupNames.size(); ++g )
        groups.push_back( m_groupNames[ g ] );
    return groups;
}

/*-------------------------------------------------------------------------*/

const CUnrealManagedArrayCollection::TAttributeVector&
CUnrealManagedArrayCollection::GetAttributes( void ) const
{GUCEF_TRACE;

    return m_attributes;
}

/*-------------------------------------------------------------------------*/

const CUnrealManagedArrayCollection::CAttribute*
CUnrealManagedArrayCollection::Find( const CORE::CString& group, const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t a=0; a<m_attributes.size(); ++a )
        if ( m_attributes[ a ].m_name == name && m_attributes[ a ].m_group == group )
            return &m_attributes[ a ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealManagedArrayCollection::GetFloats( const CORE::CString& group, const CORE::CString& name, UInt32 components, TFloatVector& out ) const
{GUCEF_TRACE;

    out.clear();
    const CAttribute* attribute = Find( group, name );
    if ( GUCEF_NULL == attribute || attribute->m_isArrayOfArrays || 0 == components )
        return false;
    if ( 1 != attribute->m_type && 3 != attribute->m_type && 9 != attribute->m_type && 10 != attribute->m_type && 4 != attribute->m_type )
        return false;
    if ( attribute->m_elementSize != components * 4 )
        return false;
    const size_t values = (size_t) attribute->m_count * components;
    out.resize( values );
    for ( size_t i=0; i<values; ++i )
        out[ i ] = LoadFloat32( &attribute->m_data[ i * 4 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealManagedArrayCollection::GetInts( const CORE::CString& group, const CORE::CString& name, UInt32 components, TInt32Vector& out ) const
{GUCEF_TRACE;

    out.clear();
    const CAttribute* attribute = Find( group, name );
    if ( GUCEF_NULL == attribute || attribute->m_isArrayOfArrays || 0 == components )
        return false;
    if ( 6 == attribute->m_type || 16 == attribute->m_type )
    {
        if ( 1 != components )
            return false;
        out.resize( attribute->m_count );
        for ( UInt32 i=0; i<attribute->m_count; ++i )
            out[ i ] = (Int32) attribute->m_data[ i ];
        return true;
    }
    if ( 2 != attribute->m_type && 5 != attribute->m_type && 35 != attribute->m_type && 50 != attribute->m_type )
        return false;
    if ( attribute->m_elementSize != components * 4 )
        return false;
    const size_t values = (size_t) attribute->m_count * components;
    out.resize( values );
    for ( size_t i=0; i<values; ++i )
        out[ i ] = (Int32) LoadUInt32( &attribute->m_data[ i * 4 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealManagedArrayCollection::GetIntArrays( const CORE::CString& group, const CORE::CString& name, TUInt32Vector& starts, TInt32Vector& values ) const
{GUCEF_TRACE;

    starts.clear();
    values.clear();
    const CAttribute* attribute = Find( group, name );
    if ( GUCEF_NULL == attribute || ( 14 != attribute->m_type && 37 != attribute->m_type ) )
        return false;
    starts = attribute->m_starts;
    if ( starts.empty() )
        starts.push_back( 0 );
    values.resize( attribute->m_data.size() / 4 );
    for ( size_t i=0; i<values.size(); ++i )
        values[ i ] = (Int32) LoadUInt32( &attribute->m_data[ i * 4 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealManagedArrayCollection::GetFloatArrays( const CORE::CString& group, const CORE::CString& name, TUInt32Vector& starts, TFloatVector& values ) const
{GUCEF_TRACE;

    starts.clear();
    values.clear();
    const CAttribute* attribute = Find( group, name );
    if ( GUCEF_NULL == attribute || ( 31 != attribute->m_type && 38 != attribute->m_type && 40 != attribute->m_type ) )
        return false;
    starts = attribute->m_starts;
    if ( starts.empty() )
        starts.push_back( 0 );
    values.resize( attribute->m_data.size() / 4 );
    for ( size_t i=0; i<values.size(); ++i )
        values[ i ] = LoadFloat32( &attribute->m_data[ i * 4 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealManagedArrayCollection::GetStrings( const CORE::CString& group, const CORE::CString& name, CORE::CString::StringVector& out ) const
{GUCEF_TRACE;

    out.clear();
    const CAttribute* attribute = Find( group, name );
    if ( GUCEF_NULL == attribute || ( 8 != attribute->m_type && 53 != attribute->m_type && 54 != attribute->m_type ) )
        return false;
    out = attribute->m_strings;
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
