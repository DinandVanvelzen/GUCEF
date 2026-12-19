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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefANIMATION_CRigValue.h"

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

const UInt32 CRigValue::TransformTranslationComponent;
const UInt32 CRigValue::TransformScaleComponent;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigValue::CRigValue( void )
    : m_type( RIGVALUE_NONE )
    , m_number( 0.0 )
    , m_vector()
    , m_quaternion()
    , m_transform()
    , m_name()
    , m_item( -1 )
    , m_items()
    , m_itemCapacity( 0 )
    , m_elementType( RIGVALUE_NONE )
    , m_elements()
    , m_spline()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigValue::CRigValue( TRigValueType type )
    : m_type( RIGVALUE_NONE )
    , m_number( 0.0 )
    , m_vector()
    , m_quaternion()
    , m_transform()
    , m_name()
    , m_item( -1 )
    , m_items()
    , m_itemCapacity( 0 )
    , m_elementType( RIGVALUE_NONE )
    , m_elements()
    , m_spline()
{GUCEF_TRACE;

    SetType( type );
}

/*-------------------------------------------------------------------------*/

CRigValue::CRigValue( const CRigValue& src )
    : m_type( src.m_type )
    , m_number( src.m_number )
    , m_vector( src.m_vector )
    , m_quaternion( src.m_quaternion )
    , m_transform( src.m_transform )
    , m_name( src.m_name )
    , m_item( src.m_item )
    , m_items( src.m_items )
    , m_itemCapacity( src.m_itemCapacity )
    , m_elementType( src.m_elementType )
    , m_elements( src.m_elements )
    , m_spline( src.m_spline )
{GUCEF_TRACE;

    m_items.reserve( m_itemCapacity );
}

/*-------------------------------------------------------------------------*/

CRigValue::~CRigValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigValue&
CRigValue::operator=( const CRigValue& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_type = src.m_type;
        m_number = src.m_number;
        m_vector = src.m_vector;
        m_quaternion = src.m_quaternion;
        m_transform = src.m_transform;
        m_name = src.m_name;
        m_item = src.m_item;
        m_items = src.m_items;
        m_itemCapacity = src.m_itemCapacity;
        m_items.reserve( m_itemCapacity );
        m_elementType = src.m_elementType;
        m_elements = src.m_elements;
        m_spline = src.m_spline;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

TRigValueType
CRigValue::GetType( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_type;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetType( TRigValueType type )
{GUCEF_TRACE;

    m_type = type;
    m_number = 0.0;
    m_vector = MATH::TFloat32Vector3D();
    m_quaternion = MATH::TFloat32Quaternion();
    m_transform = TTransform();
    m_name.Clear();
    m_item = -1;
    m_items.clear();
    m_elements.clear();
    m_spline = CRigSpline();
    m_elementType = RIGVALUE_ITEMARRAY == type ? RIGVALUE_ITEM : RIGVALUE_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::IsNumericType( TRigValueType type ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return RIGVALUE_BOOL == type || RIGVALUE_INT == type || RIGVALUE_FLOAT == type;
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::IsCompatible( TRigValueType wanted, TRigValueType actual ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return wanted == actual || ( IsNumericType( wanted ) && IsNumericType( actual ) );
}

/*-------------------------------------------------------------------------*/

const char*
CRigValue::GetTypeName( TRigValueType type )
{GUCEF_TRACE;

    static const char* const names[ RIGVALUE_COUNT ] =
        { "none", "bool", "int", "float", "name", "vector", "quaternion", "transform", "item", "itemArray", "array", "spline" };
    return (UInt32) type < (UInt32) RIGVALUE_COUNT ? names[ type ] : "none";
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::FindType( const CORE::CString& name, TRigValueType& type )
{GUCEF_TRACE;

    TRigValueType elementType = RIGVALUE_NONE;
    return FindType( name, type, elementType );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigValue::GetArrayTypeName( TRigValueType elementType )
{GUCEF_TRACE;

    return RIGVALUE_ITEM == elementType ? CORE::CString( "itemArray" ) : CORE::CString( GetTypeName( elementType ) ) + "Array";
}

/*-------------------------------------------------------------------------*/

/** The scalar type of a name: "float", "double", "FVector", "Transform"... */
static bool
FindElementType( const CORE::CString& lower, TRigValueType& type )
{GUCEF_TRACE;

    static const char* const names[][ 2 ] =
    {
        { "bool", "bool" }, { "boolean", "bool" }, { "int", "int" }, { "int32", "int" }, { "int64", "int" }, { "uint8", "int" }, { "byte", "int" },
        { "integer", "int" }, { "float", "float" }, { "double", "float" }, { "real", "float" }, { "number", "float" },
        { "name", "name" }, { "fname", "name" }, { "string", "name" }, { "fstring", "name" },
        { "vector", "vector" }, { "fvector", "vector" }, { "rotator", "vector" }, { "frotator", "vector" },
        { "quat", "quaternion" }, { "fquat", "quaternion" }, { "quaternion", "quaternion" },
        { "transform", "transform" }, { "ftransform", "transform" },
        { "item", "item" }, { "key", "item" }, { "rigelementkey", "item" }, { "frigelementkey", "item" }, { "bone", "item" },
        { "spline", "spline" }, { "controlrigspline", "spline" }, { "fcontrolrigspline", "spline" }
    };
    for ( UInt32 i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
    {
        if ( lower == names[ i ][ 0 ] )
        {
            for ( UInt32 t=0; t<(UInt32) RIGVALUE_COUNT; ++t )
            {
                if ( CORE::CString( names[ i ][ 1 ] ) == CRigValue::GetTypeName( (TRigValueType) t ) )
                {
                    type = (TRigValueType) t;
                    return true;
                }
            }
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::FindType( const CORE::CString& name, TRigValueType& type, TRigValueType& elementType )
{GUCEF_TRACE;

    elementType = RIGVALUE_NONE;
    CORE::CString lower = name.Trim( true ).Trim( false ).Lowercase();
    if ( "itemarray" == lower || "items" == lower )
    {
        type = RIGVALUE_ITEMARRAY;
        elementType = RIGVALUE_ITEM;
        return true;
    }
    if ( "array" == lower )
    {
        type = RIGVALUE_ARRAY;
        return true;
    }

    // "TArray<FVector>" and "struct array /Script/CoreUObject.Transform": the element is the last word or the part in brackets
    bool isArray = false;
    if ( lower.StartsWith( "tarray<" ) && lower.EndsWith( ">" ) )
    {
        isArray = true;
        lower = lower.SubstrFromRange( 7, lower.Length() - 1 );
    }
    else
    if ( lower.HasSubstr( " array " ) >= 0 || lower.StartsWith( "array " ) )
    {
        isArray = true;
        lower = lower.SubstrFromRange( (UInt32) lower.HasSubstr( "array " ) + 6, lower.Length() );
    }
    else
    if ( lower.Length() > 5 && lower.EndsWith( "array" ) )
    {
        isArray = true;
        lower = lower.SubstrToIndex( lower.Length() - 5 );
    }
    const Int32 comma = lower.HasChar( ',' );
    if ( comma >= 0 )
        lower = lower.SubstrToIndex( (UInt32) comma );
    const Int32 dot = lower.HasChar( '.', false );
    if ( dot >= 0 )
        lower = lower.SubstrFromRange( (UInt32) dot + 1, lower.Length() );
    TRigValueType scalar = RIGVALUE_NONE;
    if ( !FindElementType( lower.Trim( true ).Trim( false ), scalar ) )
        return false;
    if ( !isArray )
    {
        type = scalar;
        return true;
    }
    type = RIGVALUE_ITEM == scalar ? RIGVALUE_ITEMARRAY : RIGVALUE_ARRAY;
    elementType = scalar;
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CRigValue::GetNumber( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_number;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetNumber( Float64 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_number = value;
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::GetBool( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0.0 != m_number;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetBool( bool value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_number = value ? 1.0 : 0.0;
}

/*-------------------------------------------------------------------------*/

Int32
CRigValue::GetInt( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< Int32 >( m_number );
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetInt( Int32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_number = static_cast< Float64 >( value );
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CRigValue::GetVector( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_vector;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetVector( const MATH::TFloat32Vector3D& value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_vector = value;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Quaternion&
CRigValue::GetQuaternion( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_quaternion;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetQuaternion( const MATH::TFloat32Quaternion& value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_quaternion = value;
}

/*-------------------------------------------------------------------------*/

const CRigValue::TTransform&
CRigValue::GetTransform( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_transform;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetTransform( const TTransform& value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_transform = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigValue::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetName( const CORE::CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

Int32
CRigValue::GetItem( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_item;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetItem( Int32 bone ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_item = bone;
}

/*-------------------------------------------------------------------------*/

const CRigValue::TItemVector&
CRigValue::GetItems( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_items;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::ReserveItems( UInt32 count )
{GUCEF_TRACE;

    m_itemCapacity = count;
    m_items.reserve( count );
}

/*-------------------------------------------------------------------------*/

void
CRigValue::ClearItems( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_items.clear();
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::AddItem( Int32 bone ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_items.size() >= m_itemCapacity )
        return false;
    m_items.push_back( bone );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::CopyContentFrom( const CRigValue& src ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( IsNumericType( m_type ) && IsNumericType( src.m_type ) )
    {
        if ( RIGVALUE_BOOL == m_type )
            m_number = 0.0 != src.m_number ? 1.0 : 0.0;
        else
        if ( RIGVALUE_INT == m_type )
            m_number = static_cast< Float64 >( static_cast< Int32 >( src.m_number ) );
        else
            m_number = src.m_number;
        return true;
    }
    if ( m_type != src.m_type )
        return false;
    if ( RIGVALUE_ARRAY == m_type )
    {
        if ( RIGVALUE_NONE == m_elementType )
            m_elementType = src.m_elementType;
        if ( m_elementType != src.m_elementType )
            return false;
        m_elements = src.m_elements;
        return true;
    }
    switch ( m_type )
    {
        case RIGVALUE_SPLINE:       m_spline = src.m_spline; break;
        case RIGVALUE_NAME:         m_name = src.m_name; break;
        case RIGVALUE_VECTOR:       m_vector = src.m_vector; break;
        case RIGVALUE_QUATERNION:   m_quaternion = src.m_quaternion; break;
        case RIGVALUE_TRANSFORM:    m_transform = src.m_transform; break;
        case RIGVALUE_ITEM:         m_item = src.m_item; break;
        case RIGVALUE_ITEMARRAY:
        {
            m_items = src.m_items;
            break;
        }
        default:
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::IsArrayType( TRigValueType type ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return RIGVALUE_ARRAY == type || RIGVALUE_ITEMARRAY == type;
}

/*-------------------------------------------------------------------------*/

TRigValueType
CRigValue::GetElementType( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return IsArrayType( m_type ) ? m_elementType : RIGVALUE_NONE;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetArrayType( TRigValueType elementType )
{GUCEF_TRACE;

    SetType( RIGVALUE_ITEM == elementType ? RIGVALUE_ITEMARRAY : RIGVALUE_ARRAY );
    m_elementType = elementType;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::ReserveElements( UInt32 count )
{GUCEF_TRACE;

    if ( RIGVALUE_ITEMARRAY == m_type )
        ReserveItems( count );
    else
        m_elements.reserve( count );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigValue::GetElementCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return RIGVALUE_ITEMARRAY == m_type ? static_cast< UInt32 >( m_items.size() ) : ( RIGVALUE_ARRAY == m_type ? static_cast< UInt32 >( m_elements.size() ) : 0 );
}

/*-------------------------------------------------------------------------*/

UInt32
CRigValue::GetElementCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return RIGVALUE_ITEMARRAY == m_type ? static_cast< UInt32 >( m_items.capacity() ) : ( RIGVALUE_ARRAY == m_type ? static_cast< UInt32 >( m_elements.capacity() ) : 0 );
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::GetElement( UInt32 index, CRigValue& element ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= GetElementCount() )
        return false;
    if ( RIGVALUE_ITEMARRAY == m_type )
    {
        if ( RIGVALUE_ITEM != element.m_type )
            return false;
        element.m_item = m_items[ index ];
        return true;
    }
    return element.CopyContentFrom( m_elements[ index ] );
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::SetElement( UInt32 index, const CRigValue& element ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= GetElementCount() )
        return false;
    if ( RIGVALUE_ITEMARRAY == m_type )
    {
        if ( RIGVALUE_ITEM != element.m_type )
            return false;
        m_items[ index ] = element.m_item;
        return true;
    }
    return m_elements[ index ].CopyContentFrom( element );
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::InsertElement( UInt32 index, const CRigValue& element ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = GetElementCount();
    if ( index > count )
        index = count;
    if ( RIGVALUE_ITEMARRAY == m_type )
    {
        if ( RIGVALUE_ITEM != element.m_type )
            return false;
        m_items.insert( m_items.begin() + index, element.m_item );
        return true;
    }
    if ( RIGVALUE_ARRAY != m_type )
        return false;
    CRigValue fresh( m_elementType );
    if ( !fresh.CopyContentFrom( element ) )
        return false;
    m_elements.insert( m_elements.begin() + index, fresh );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::AddElement( const CRigValue& element ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return InsertElement( GetElementCount(), element );
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::RemoveElementAt( UInt32 index ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( index >= GetElementCount() )
        return false;
    if ( RIGVALUE_ITEMARRAY == m_type )
        m_items.erase( m_items.begin() + index );
    else
        m_elements.erase( m_elements.begin() + index );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::ResizeElements( UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( RIGVALUE_ITEMARRAY == m_type )
        m_items.resize( count, -1 );
    else
    if ( RIGVALUE_ARRAY == m_type )
        m_elements.resize( count, CRigValue( m_elementType ) );
}

/*-------------------------------------------------------------------------*/

void
CRigValue::ClearElements( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_items.clear();
    m_elements.clear();
}

/*-------------------------------------------------------------------------*/

void
CRigValue::ReverseElements( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const size_t count = RIGVALUE_ITEMARRAY == m_type ? m_items.size() : m_elements.size();
    for ( size_t i=0; i<count / 2; ++i )
    {
        if ( RIGVALUE_ITEMARRAY == m_type )
        {
            const Int32 held = m_items[ i ];
            m_items[ i ] = m_items[ count - 1 - i ];
            m_items[ count - 1 - i ] = held;
        }
        else
        {
            const CRigValue held( m_elements[ i ] );
            m_elements[ i ] = m_elements[ count - 1 - i ];
            m_elements[ count - 1 - i ] = held;
        }
    }
}

/*-------------------------------------------------------------------------*/

Int32
CRigValue::FindElement( const CRigValue& element ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = GetElementCount();
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( RIGVALUE_ITEMARRAY == m_type )
        {
            if ( m_items[ i ] == element.m_item )
                return static_cast< Int32 >( i );
        }
        else
        if ( m_elements[ i ].IsEqualContent( element ) )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::IsEqualContent( const CRigValue& other ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( IsNumericType( m_type ) && IsNumericType( other.m_type ) )
        return m_number == other.m_number;
    if ( m_type != other.m_type )
        return false;
    switch ( m_type )
    {
        case RIGVALUE_NAME:     return m_name == other.m_name;
        case RIGVALUE_ITEM:     return m_item == other.m_item;
        case RIGVALUE_ITEMARRAY: return m_items == other.m_items;
        case RIGVALUE_ARRAY:
        {
            if ( m_elements.size() != other.m_elements.size() )
                return false;
            for ( size_t i=0; i<m_elements.size(); ++i )
            {
                if ( !m_elements[ i ].IsEqualContent( other.m_elements[ i ] ) )
                    return false;
            }
            return true;
        }
        case RIGVALUE_VECTOR:
        case RIGVALUE_QUATERNION:
        case RIGVALUE_TRANSFORM:
        {
            const UInt32 components = GetComponentCount( m_type );
            for ( UInt32 c=0; c<components; ++c )
            {
                if ( GetComponent( c ) != other.GetComponent( c ) )
                    return false;
            }
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

const CRigSpline&
CRigValue::GetSpline( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_spline;
}

/*-------------------------------------------------------------------------*/

CRigSpline&
CRigValue::AccessSpline( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_spline;
}

/*-------------------------------------------------------------------------*/

bool
CRigValue::FindComponent( TRigValueType type, const CORE::CString& name, UInt32& component )
{GUCEF_TRACE;

    static const char* const vectorNames[ 6 ] = { "x", "y", "z", "pitch", "yaw", "roll" };
    static const char* const quaternionNames[ 4 ] = { "x", "y", "z", "w" };
    const CORE::CString lower = name.Lowercase();
    if ( RIGVALUE_VECTOR == type )
    {
        for ( UInt32 i=0; i<6; ++i )
        {
            if ( lower == vectorNames[ i ] )
            {
                component = i % 3;
                return true;
            }
        }
        return false;
    }
    if ( RIGVALUE_QUATERNION == type )
    {
        for ( UInt32 i=0; i<4; ++i )
        {
            if ( lower == quaternionNames[ i ] )
            {
                component = i;
                return true;
            }
        }
        return false;
    }
    if ( RIGVALUE_TRANSFORM == type )
    {
        static const char* const parts[ 3 ] = { "rotation.", "translation.", "scale3d." };
        for ( UInt32 p=0; p<3; ++p )
        {
            const CORE::CString prefix = parts[ p ];
            if ( lower.StartsWith( prefix ) )
            {
                const CORE::CString leaf = lower.SubstrFromRange( prefix.Length(), lower.Length() );
                const UInt32 count = 0 == p ? 4 : 3;
                for ( UInt32 i=0; i<count; ++i )
                {
                    if ( leaf == quaternionNames[ i ] )
                    {
                        component = ( 0 == p ? 0 : ( 1 == p ? TransformTranslationComponent : TransformScaleComponent ) ) + i;
                        return true;
                    }
                }
            }
        }
        if ( lower.StartsWith( "scale." ) )
            return FindComponent( type, CORE::CString( "scale3d." ) + lower.SubstrFromRange( 6, lower.Length() ), component );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigValue::GetComponentCount( TRigValueType type ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return RIGVALUE_VECTOR == type ? 3 : ( RIGVALUE_QUATERNION == type ? 4 : ( RIGVALUE_TRANSFORM == type ? 10 : 0 ) );
}

/*-------------------------------------------------------------------------*/

Float64
CRigValue::GetComponent( UInt32 component ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( RIGVALUE_VECTOR == m_type )
        return component < 3 ? static_cast< Float64 >( m_vector.GetComponent( component ) ) : 0.0;
    if ( RIGVALUE_QUATERNION == m_type )
    {
        switch ( component )
        {
            case 0: return m_quaternion.x;
            case 1: return m_quaternion.y;
            case 2: return m_quaternion.z;
            case 3: return m_quaternion.w;
            default: return 0.0;
        }
    }
    if ( RIGVALUE_TRANSFORM == m_type )
    {
        if ( component < 4 )
        {
            const MATH::TFloat32Quaternion& q = m_transform.rotation;
            return 0 == component ? q.x : ( 1 == component ? q.y : ( 2 == component ? q.z : q.w ) );
        }
        if ( component < TransformScaleComponent )
            return m_transform.position.GetComponent( component - TransformTranslationComponent );
        if ( component < 10 )
            return m_transform.scale.GetComponent( component - TransformScaleComponent );
    }
    return 0.0;
}

/*-------------------------------------------------------------------------*/

void
CRigValue::SetComponent( UInt32 component, Float64 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 narrowed = static_cast< Float32 >( value );
    if ( RIGVALUE_VECTOR == m_type )
    {
        if ( component < 3 )
            m_vector.SetComponent( component, narrowed );
        return;
    }
    if ( RIGVALUE_QUATERNION == m_type )
    {
        switch ( component )
        {
            case 0: m_quaternion.x = narrowed; break;
            case 1: m_quaternion.y = narrowed; break;
            case 2: m_quaternion.z = narrowed; break;
            case 3: m_quaternion.w = narrowed; break;
            default: break;
        }
        return;
    }
    if ( RIGVALUE_TRANSFORM == m_type )
    {
        if ( component < 4 )
        {
            MATH::TFloat32Quaternion& q = m_transform.rotation;
            if ( 0 == component )       q.x = narrowed;
            else if ( 1 == component )  q.y = narrowed;
            else if ( 2 == component )  q.z = narrowed;
            else                        q.w = narrowed;
        }
        else
        if ( component < TransformScaleComponent )
            m_transform.position.SetComponent( component - TransformTranslationComponent, narrowed );
        else
        if ( component < 10 )
            m_transform.scale.SetComponent( component - TransformScaleComponent, narrowed );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigValue::ToText( void ) const
{GUCEF_TRACE;

    switch ( m_type )
    {
        case RIGVALUE_BOOL:         return CORE::BoolToString( 0.0 != m_number );
        case RIGVALUE_INT:          return CORE::ToString( static_cast< Int32 >( m_number ) );
        case RIGVALUE_FLOAT:        return CORE::DoubleToString( m_number );
        case RIGVALUE_NAME:         return m_name;
        case RIGVALUE_VECTOR:       return m_vector.ToString();
        case RIGVALUE_QUATERNION:   return m_quaternion.ToString();
        case RIGVALUE_TRANSFORM:    return m_transform.ToString();
        case RIGVALUE_ITEM:         return CORE::ToString( m_item );
        case RIGVALUE_ITEMARRAY:    return CORE::ToString( static_cast< UInt32 >( m_items.size() ) ) + " items";
        case RIGVALUE_ARRAY:        return CORE::ToString( static_cast< UInt32 >( m_elements.size() ) ) + " elements";
        case RIGVALUE_SPLINE:       return CORE::ToString( m_spline.GetPointCount() ) + " point spline";
        default:                    return CORE::CString();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
