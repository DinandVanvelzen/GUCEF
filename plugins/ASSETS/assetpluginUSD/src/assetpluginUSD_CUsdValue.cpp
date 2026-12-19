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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginUSD_CUsdValue.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const CUsdValue&
EmptyValue( void )
{GUCEF_TRACE;

    static const CUsdValue empty;
    return empty;
}

/*-------------------------------------------------------------------------*/

static bool
SameReal( Float64 a, Float64 b )
{GUCEF_TRACE;

    return a == b || ( a != a && b != b );
}

/*-------------------------------------------------------------------------*/

CUsdValue::CUsdValue( void )
    : m_kind( KIND_NONE )
    , m_itemKind( KIND_NONE )
    , m_scalarType( SCALAR_DOUBLE )
    , m_shape( SHAPE_SCALAR )
    , m_dimension( 1 )
    , m_isArray( false )
    , m_isExplicit( false )
    , m_reals()
    , m_ints()
    , m_strings()
    , m_children()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdValue::CUsdValue( const CUsdValue& src )
    : m_kind( src.m_kind )
    , m_itemKind( src.m_itemKind )
    , m_scalarType( src.m_scalarType )
    , m_shape( src.m_shape )
    , m_dimension( src.m_dimension )
    , m_isArray( src.m_isArray )
    , m_isExplicit( src.m_isExplicit )
    , m_reals( src.m_reals )
    , m_ints( src.m_ints )
    , m_strings( src.m_strings )
    , m_children( src.m_children )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdValue::~CUsdValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdValue&
CUsdValue::operator=( const CUsdValue& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_kind = src.m_kind;
        m_itemKind = src.m_itemKind;
        m_scalarType = src.m_scalarType;
        m_shape = src.m_shape;
        m_dimension = src.m_dimension;
        m_isArray = src.m_isArray;
        m_isExplicit = src.m_isExplicit;
        m_reals = src.m_reals;
        m_ints = src.m_ints;
        m_strings = src.m_strings;
        m_children = src.m_children;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::Reset( EKind kind )
{GUCEF_TRACE;

    m_kind = kind;
    m_itemKind = KIND_NONE;
    m_scalarType = SCALAR_DOUBLE;
    m_shape = SHAPE_SCALAR;
    m_dimension = 1;
    m_isArray = false;
    m_isExplicit = false;
    m_reals.clear();
    m_ints.clear();
    m_strings.clear();
    m_children.clear();
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::Clear( void )
{GUCEF_TRACE;

    Reset( KIND_NONE );
}

/*-------------------------------------------------------------------------*/

CUsdValue::EKind
CUsdValue::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

bool
CUsdValue::IsNone( void ) const
{GUCEF_TRACE;

    return KIND_NONE == m_kind;
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetBlock( void )
{GUCEF_TRACE;

    Reset( KIND_BLOCK );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetAnimationBlock( void )
{GUCEF_TRACE;

    Reset( KIND_ANIMATION_BLOCK );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetNumeric( EScalarType scalarType, EShape shape, UInt32 dimension, bool isArray )
{GUCEF_TRACE;

    Reset( KIND_NUMERIC );
    m_scalarType = scalarType;
    m_shape = shape;
    m_dimension = SHAPE_QUATERNION == shape ? 4 : ( SHAPE_SCALAR == shape ? 1 : dimension );
    m_isArray = isArray;
}

/*-------------------------------------------------------------------------*/

CUsdValue::EScalarType
CUsdValue::GetScalarType( void ) const
{GUCEF_TRACE;

    return m_scalarType;
}

/*-------------------------------------------------------------------------*/

CUsdValue::EShape
CUsdValue::GetShape( void ) const
{GUCEF_TRACE;

    return m_shape;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetDimension( void ) const
{GUCEF_TRACE;

    return m_dimension;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetTupleSize( void ) const
{GUCEF_TRACE;

    switch ( m_shape )
    {
        case SHAPE_VECTOR: return m_dimension;
        case SHAPE_QUATERNION: return 4;
        case SHAPE_MATRIX: return m_dimension * m_dimension;
        default: return 1;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdValue::IsArray( void ) const
{GUCEF_TRACE;

    return m_isArray;
}

/*-------------------------------------------------------------------------*/

bool
CUsdValue::HasIntegerStorage( void ) const
{GUCEF_TRACE;

    return m_scalarType <= SCALAR_UINT64;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetNumberCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( HasIntegerStorage() ? m_ints.size() : m_reals.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetElementCount( void ) const
{GUCEF_TRACE;

    switch ( m_kind )
    {
        case KIND_NUMERIC: return GetNumberCount() / GetTupleSize();
        case KIND_TOKEN:
        case KIND_STRING:
        case KIND_ASSET_PATH:
        case KIND_PATH:
        case KIND_PATH_EXPRESSION: return (UInt32) m_strings.size();
        default: return KIND_NONE == m_kind ? 0 : 1;
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::AppendInt( Int64 value )
{GUCEF_TRACE;

    if ( HasIntegerStorage() )
        m_ints.push_back( value );
    else
        m_reals.push_back( (Float64) value );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::AppendReal( Float64 value )
{GUCEF_TRACE;

    if ( HasIntegerStorage() )
        m_ints.push_back( (Int64) value );
    else
        m_reals.push_back( value );
}

/*-------------------------------------------------------------------------*/

Int64
CUsdValue::GetInt( UInt32 index ) const
{GUCEF_TRACE;

    if ( HasIntegerStorage() )
        return index < m_ints.size() ? m_ints[ index ] : 0;
    return index < m_reals.size() ? (Int64) m_reals[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

Float64
CUsdValue::GetReal( UInt32 index ) const
{GUCEF_TRACE;

    if ( HasIntegerStorage() )
    {
        if ( index >= m_ints.size() )
            return 0.0;
        return SCALAR_UINT64 == m_scalarType ? (Float64) (UInt64) m_ints[ index ] : (Float64) m_ints[ index ];
    }
    return index < m_reals.size() ? m_reals[ index ] : 0.0;
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetString( EKind kind, const CORE::CString& value )
{GUCEF_TRACE;

    Reset( kind );
    m_strings.push_back( value );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetStringArray( EKind kind )
{GUCEF_TRACE;

    Reset( kind );
    m_isArray = true;
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::AppendString( const CORE::CString& value )
{GUCEF_TRACE;

    m_strings.push_back( value );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdValue::GetString( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_strings.size() ? m_strings[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetEnumeration( EKind kind, Int32 value )
{GUCEF_TRACE;

    Reset( kind );
    m_ints.push_back( value );
}

/*-------------------------------------------------------------------------*/

Int32
CUsdValue::GetEnumeration( void ) const
{GUCEF_TRACE;

    return m_ints.empty() ? 0 : (Int32) m_ints[ 0 ];
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetDictionary( void )
{GUCEF_TRACE;

    Reset( KIND_DICTIONARY );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetVariantSelections( void )
{GUCEF_TRACE;

    Reset( KIND_VARIANT_SELECTIONS );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::AddEntry( const CORE::CString& key, const CUsdValue& value )
{GUCEF_TRACE;

    m_strings.push_back( key );
    m_children.push_back( value );
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_children.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdValue::GetEntryKey( UInt32 index ) const
{GUCEF_TRACE;

    return GetString( index );
}

/*-------------------------------------------------------------------------*/

const CUsdValue&
CUsdValue::GetEntryValue( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_children.size() ? m_children[ index ] : EmptyValue();
}

/*-------------------------------------------------------------------------*/

const CUsdValue*
CUsdValue::FindEntry( const CORE::CString& key ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_strings.size() && i<m_children.size(); ++i )
        if ( m_strings[ i ] == key )
            return &m_children[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetListOp( EKind itemKind, bool isExplicit )
{GUCEF_TRACE;

    Reset( KIND_LIST_OP );
    m_itemKind = itemKind;
    m_isExplicit = isExplicit;
    m_ints.assign( LISTOP_SECTION_COUNT, 0 );
}

/*-------------------------------------------------------------------------*/

CUsdValue::EKind
CUsdValue::GetItemKind( void ) const
{GUCEF_TRACE;

    return m_itemKind;
}

/*-------------------------------------------------------------------------*/

bool
CUsdValue::IsListOpExplicit( void ) const
{GUCEF_TRACE;

    return m_isExplicit;
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::AddListOpItem( EListOpSection section, const CUsdValue& item )
{GUCEF_TRACE;

    if ( KIND_LIST_OP != m_kind || section >= LISTOP_SECTION_COUNT )
        return;
    size_t position = 0;
    for ( UInt32 s=0; s<=(UInt32) section; ++s )
        position += (size_t) m_ints[ s ];
    m_children.insert( m_children.begin() + position, item );
    ++m_ints[ section ];
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetListOpItemCount( EListOpSection section ) const
{GUCEF_TRACE;

    return KIND_LIST_OP == m_kind && section < LISTOP_SECTION_COUNT ? (UInt32) m_ints[ section ] : 0;
}

/*-------------------------------------------------------------------------*/

const CUsdValue&
CUsdValue::GetListOpItem( EListOpSection section, UInt32 index ) const
{GUCEF_TRACE;

    if ( index >= GetListOpItemCount( section ) )
        return EmptyValue();
    size_t position = index;
    for ( UInt32 s=0; s<(UInt32) section; ++s )
        position += (size_t) m_ints[ s ];
    return m_children[ position ];
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetList( EKind itemKind )
{GUCEF_TRACE;

    Reset( KIND_LIST );
    m_itemKind = itemKind;
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::AddListItem( const CUsdValue& item )
{GUCEF_TRACE;

    m_children.push_back( item );
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetListItemCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_children.size();
}

/*-------------------------------------------------------------------------*/

const CUsdValue&
CUsdValue::GetListItem( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_children.size() ? m_children[ index ] : EmptyValue();
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetTimeSamples( void )
{GUCEF_TRACE;

    Reset( KIND_TIME_SAMPLES );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::AddTimeSample( Float64 time, const CUsdValue& value )
{GUCEF_TRACE;

    m_reals.push_back( time );
    m_children.push_back( value );
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetTimeSampleCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_children.size();
}

/*-------------------------------------------------------------------------*/

Float64
CUsdValue::GetTimeSampleTime( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_reals.size() ? m_reals[ index ] : 0.0;
}

/*-------------------------------------------------------------------------*/

const CUsdValue&
CUsdValue::GetTimeSampleValue( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_children.size() ? m_children[ index ] : EmptyValue();
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetLayerOffset( Float64 offset, Float64 scale )
{GUCEF_TRACE;

    Reset( KIND_LAYER_OFFSET );
    m_reals.push_back( offset );
    m_reals.push_back( scale );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetReference( EKind kind, const CORE::CString& assetPath, const CORE::CString& primPath, Float64 offset, Float64 scale )
{GUCEF_TRACE;

    Reset( kind );
    m_strings.push_back( assetPath );
    m_strings.push_back( primPath );
    m_reals.push_back( offset );
    m_reals.push_back( scale );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetCustomData( const CUsdValue& customData )
{GUCEF_TRACE;

    m_children.assign( 1, customData );
}

/*-------------------------------------------------------------------------*/

const CUsdValue*
CUsdValue::GetCustomData( void ) const
{GUCEF_TRACE;

    return KIND_REFERENCE == m_kind && !m_children.empty() ? &m_children[ 0 ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdValue::GetAssetPath( void ) const
{GUCEF_TRACE;

    return GetString( 0 );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdValue::GetPrimPath( void ) const
{GUCEF_TRACE;

    return GetString( 1 );
}

/*-------------------------------------------------------------------------*/

Float64
CUsdValue::GetLayerOffsetOffset( void ) const
{GUCEF_TRACE;

    return m_reals.size() >= 2 ? m_reals[ 0 ] : 0.0;
}

/*-------------------------------------------------------------------------*/

Float64
CUsdValue::GetLayerOffsetScale( void ) const
{GUCEF_TRACE;

    return m_reals.size() >= 2 ? m_reals[ 1 ] : 1.0;
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetRelocates( void )
{GUCEF_TRACE;

    Reset( KIND_RELOCATES );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::AddRelocate( const CORE::CString& sourcePath, const CORE::CString& targetPath )
{GUCEF_TRACE;

    m_strings.push_back( sourcePath );
    m_strings.push_back( targetPath );
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetRelocateCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_strings.size() / 2 );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdValue::GetRelocateSource( UInt32 index ) const
{GUCEF_TRACE;

    return GetString( index * 2 );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdValue::GetRelocateTarget( UInt32 index ) const
{GUCEF_TRACE;

    return GetString( index * 2 + 1 );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetSpline( const GUCEF::vector< UInt8 >& blob )
{GUCEF_TRACE;

    Reset( KIND_SPLINE );
    m_ints.assign( blob.begin(), blob.end() );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::AddSplineCustomData( Float64 time, const CUsdValue& customData )
{GUCEF_TRACE;

    m_reals.push_back( time );
    m_children.push_back( customData );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::GetSplineBlob( GUCEF::vector< UInt8 >& blob ) const
{GUCEF_TRACE;

    blob.clear();
    blob.reserve( m_ints.size() );
    for ( size_t i=0; i<m_ints.size(); ++i )
        blob.push_back( (UInt8) m_ints[ i ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValue::GetSplineCustomDataCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_children.size();
}

/*-------------------------------------------------------------------------*/

Float64
CUsdValue::GetSplineCustomDataTime( UInt32 index ) const
{GUCEF_TRACE;

    return GetTimeSampleTime( index );
}

/*-------------------------------------------------------------------------*/

const CUsdValue&
CUsdValue::GetSplineCustomData( UInt32 index ) const
{GUCEF_TRACE;

    return GetListItem( index );
}

/*-------------------------------------------------------------------------*/

void
CUsdValue::SetArrayEdit( const CUsdValue& values, const CUsdValue& indexes )
{GUCEF_TRACE;

    Reset( KIND_ARRAY_EDIT );
    m_children.push_back( values );
    m_children.push_back( indexes );
}

/*-------------------------------------------------------------------------*/

const CUsdValue&
CUsdValue::GetArrayEditValues( void ) const
{GUCEF_TRACE;

    return GetListItem( 0 );
}

/*-------------------------------------------------------------------------*/

const CUsdValue&
CUsdValue::GetArrayEditIndexes( void ) const
{GUCEF_TRACE;

    return GetListItem( 1 );
}

/*-------------------------------------------------------------------------*/

bool
CUsdValue::operator==( const CUsdValue& other ) const
{GUCEF_TRACE;

    if ( m_kind != other.m_kind || m_itemKind != other.m_itemKind || m_isArray != other.m_isArray || m_isExplicit != other.m_isExplicit )
        return false;
    if ( KIND_NUMERIC == m_kind && ( m_scalarType != other.m_scalarType || m_shape != other.m_shape || m_dimension != other.m_dimension ) )
        return false;
    if ( m_ints != other.m_ints || m_strings != other.m_strings || m_reals.size() != other.m_reals.size() || m_children.size() != other.m_children.size() )
        return false;
    for ( size_t i=0; i<m_reals.size(); ++i )
        if ( !SameReal( m_reals[ i ], other.m_reals[ i ] ) )
            return false;
    for ( size_t i=0; i<m_children.size(); ++i )
        if ( !( m_children[ i ] == other.m_children[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdValue::operator!=( const CUsdValue& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
ScalarTypeName( CUsdValue::EScalarType type )
{GUCEF_TRACE;

    static const char* const names[] = { "bool", "uchar", "int", "uint", "int64", "uint64", "half", "float", "double", "timecode" };
    return names[ type ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdValue::ToDebugString( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    switch ( m_kind )
    {
        case KIND_NONE: return "<none>";
        case KIND_BLOCK: return "None";
        case KIND_ANIMATION_BLOCK: return "AnimationBlock";
        case KIND_NUMERIC:
        {
            CORE::CString typeName = ScalarTypeName( m_scalarType );
            if ( SHAPE_VECTOR == m_shape )
                typeName += CORE::UInt32ToString( m_dimension );
            else
            if ( SHAPE_QUATERNION == m_shape )
                typeName = "quat" + ( SCALAR_DOUBLE == m_scalarType ? CORE::CString( "d" ) : ( SCALAR_FLOAT == m_scalarType ? CORE::CString( "f" ) : CORE::CString( "h" ) ) );
            else
            if ( SHAPE_MATRIX == m_shape )
                typeName = "matrix" + CORE::UInt32ToString( m_dimension ) + "d";
            text = typeName + ( m_isArray ? "[] " : " " );
            const UInt32 tuple = GetTupleSize();
            const UInt32 count = GetNumberCount();
            if ( m_isArray )
                text += "[";
            for ( UInt32 i=0; i<count; ++i )
            {
                if ( tuple > 1 && 0 == i % tuple )
                    text += "(";
                text += HasIntegerStorage() ? CORE::Int64ToString( GetInt( i ) ) : CORE::DoubleToString( GetReal( i ) );
                if ( tuple > 1 && tuple - 1 == i % tuple )
                    text += ")";
                if ( i + 1 < count )
                    text += ", ";
            }
            if ( m_isArray )
                text += "]";
            return text;
        }
        case KIND_TOKEN: text = "token"; break;
        case KIND_STRING: text = "string"; break;
        case KIND_ASSET_PATH: text = "asset"; break;
        case KIND_PATH: text = "path"; break;
        case KIND_PATH_EXPRESSION: text = "pathExpression"; break;
        case KIND_SPECIFIER:
        case KIND_PERMISSION:
        case KIND_VARIABILITY:
            return ( KIND_SPECIFIER == m_kind ? CORE::CString( "specifier " ) : ( KIND_PERMISSION == m_kind ? CORE::CString( "permission " ) : CORE::CString( "variability " ) ) ) + CORE::Int32ToString( GetEnumeration() );
        case KIND_DICTIONARY:
        case KIND_VARIANT_SELECTIONS:
            text = KIND_DICTIONARY == m_kind ? "dictionary {" : "variants {";
            for ( size_t i=0; i<m_children.size(); ++i )
                text += ( i > 0 ? ", " : " " ) + m_strings[ i ] + " = " + m_children[ i ].ToDebugString();
            return text + " }";
        case KIND_LIST_OP:
        case KIND_LIST:
        {
            static const char* const sections[] = { "explicit", "added", "prepended", "appended", "deleted", "ordered" };
            text = KIND_LIST_OP == m_kind ? ( m_isExplicit ? "listop(explicit) {" : "listop {" ) : "list [";
            size_t at = 0;
            for ( UInt32 s=0; s<( KIND_LIST_OP == m_kind ? (UInt32) LISTOP_SECTION_COUNT : 1U ); ++s )
            {
                const size_t count = KIND_LIST_OP == m_kind ? (size_t) m_ints[ s ] : m_children.size();
                if ( 0 == count )
                    continue;
                if ( KIND_LIST_OP == m_kind )
                    text += CORE::CString( " " ) + sections[ s ] + ":";
                for ( size_t i=0; i<count; ++i, ++at )
                    text += " " + m_children[ at ].ToDebugString();
            }
            return text + ( KIND_LIST_OP == m_kind ? " }" : " ]" );
        }
        case KIND_TIME_SAMPLES:
            text = "timeSamples {";
            for ( size_t i=0; i<m_children.size(); ++i )
                text += CORE::CString( i > 0 ? ", " : " " ) + CORE::DoubleToString( m_reals[ i ] ) + ": " + m_children[ i ].ToDebugString();
            return text + " }";
        case KIND_REFERENCE:
        case KIND_PAYLOAD:
            text = KIND_REFERENCE == m_kind ? "reference @" : "payload @";
            text += GetAssetPath() + "@<" + GetPrimPath() + "> (offset " + CORE::DoubleToString( GetLayerOffsetOffset() ) + ", scale " + CORE::DoubleToString( GetLayerOffsetScale() ) + ")";
            if ( GUCEF_NULL != GetCustomData() )
                text += " " + GetCustomData()->ToDebugString();
            return text;
        case KIND_LAYER_OFFSET:
            return "layerOffset (offset " + CORE::DoubleToString( GetLayerOffsetOffset() ) + ", scale " + CORE::DoubleToString( GetLayerOffsetScale() ) + ")";
        case KIND_RELOCATES:
            text = "relocates {";
            for ( UInt32 i=0; i<GetRelocateCount(); ++i )
                text += " <" + GetRelocateSource( i ) + ">: <" + GetRelocateTarget( i ) + ">";
            return text + " }";
        case KIND_SPLINE:
            return "spline (" + CORE::UInt32ToString( (UInt32) m_ints.size() ) + " bytes, " + CORE::UInt32ToString( (UInt32) m_children.size() ) + " custom data)";
        case KIND_ARRAY_EDIT:
            return "edit (" + GetArrayEditValues().ToDebugString() + "; " + GetArrayEditIndexes().ToDebugString() + ")";
        default: return "<unknown>";
    }
    // the string kinds
    if ( m_isArray )
        text += "[]";
    text += " ";
    if ( m_isArray )
        text += "[";
    for ( size_t i=0; i<m_strings.size(); ++i )
        text += ( i > 0 ? ", \"" : "\"" ) + m_strings[ i ] + "\"";
    if ( m_isArray )
        text += "]";
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
