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

#include "dvcppstringutils.h"

#include <limits>

#include "gucefMATH_CFloat16.h"

#include "assetpluginUSD_CUsdTextValueParser.h"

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

/** True for the text of a number that is written as an integer: an optional minus and digits only */
static bool
IsIntegerLiteral( const CORE::CString& text )
{GUCEF_TRACE;

    const char* data = text.C_String();
    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    UInt32 i = ( length > 0 && '-' == data[ 0 ] ) ? 1 : 0;
    if ( i >= length )
        return false;
    for ( ; i<length; ++i )
        if ( data[ i ] < '0' || data[ i ] > '9' )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the digits of an integer literal; false when the magnitude does not fit in 64 bits */
static bool
ReadIntegerMagnitude( const CORE::CString& text, bool& negative, UInt64& magnitude )
{GUCEF_TRACE;

    const char* data = text.C_String();
    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    UInt32 i = 0;
    negative = false;
    if ( length > 0 && '-' == data[ 0 ] )
    {
        negative = true;
        i = 1;
    }
    magnitude = 0;
    for ( ; i<length; ++i )
    {
        const UInt64 digit = (UInt64) ( data[ i ] - '0' );
        if ( magnitude > ( 0xFFFFFFFFFFFFFFFFULL - digit ) / 10 )
            return false;
        magnitude = magnitude * 10 + digit;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Rounds a value to what the type stores */
static Float64
Quantize( CUsdValue::EScalarType scalarType, Float64 value )
{GUCEF_TRACE;

    if ( CUsdValue::SCALAR_FLOAT == scalarType )
        return (Float64) (Float32) value;
    if ( CUsdValue::SCALAR_HALF == scalarType )
        return (Float64) MATH::CFloat16::FromFloat32( (Float32) value ).ToFloat32();
    return value;
}

/*-------------------------------------------------------------------------*/

static bool
IsKeyword( const CUsdTextToken& token, const char* text )
{GUCEF_TRACE;

    return token.IsIdentifier( text );
}

/*-------------------------------------------------------------------------*/

CUsdTextValueParser::CUsdTextValueParser( CUsdTextTokenStream& stream )
    : m_stream( stream )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseReal( Float64& value )
{GUCEF_TRACE;

    CORE::CString text;
    if ( !m_stream.TakeNumber( text ) )
        return false;
    if ( "nan" == text )
    {
        value = std::numeric_limits< Float64 >::quiet_NaN();
        return true;
    }
    if ( "inf" == text || "-inf" == text )
    {
        const Float64 infinity = std::numeric_limits< Float64 >::infinity();
        value = "inf" == text ? infinity : -infinity;
        return true;
    }
    if ( !CORE::TryParseFloat64Invariant( text, value ) )
        return m_stream.Fail( "The number " + text + " cannot be read" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseScalar( CUsdValue::EScalarType scalarType, CUsdValue& out )
{GUCEF_TRACE;

    const CUsdTextToken& token = m_stream.Peek();
    if ( CUsdValue::SCALAR_BOOL == scalarType )
    {
        if ( token.IsIdentifier( "true" ) || ( CUsdTextToken::TYPE_NUMBER == token.GetType() && "1" == token.GetText() ) )
        {
            m_stream.Take();
            out.AppendInt( 1 );
            return true;
        }
        if ( token.IsIdentifier( "false" ) || ( CUsdTextToken::TYPE_NUMBER == token.GetType() && "0" == token.GetText() ) )
        {
            m_stream.Take();
            out.AppendInt( 0 );
            return true;
        }
        return m_stream.Fail( "Expected true or false but found " + token.Describe() );
    }
    if ( CUsdValue::SCALAR_DOUBLE == scalarType || CUsdValue::SCALAR_FLOAT == scalarType || CUsdValue::SCALAR_HALF == scalarType || CUsdValue::SCALAR_TIMECODE == scalarType )
    {
        Float64 value = 0;
        if ( !ParseReal( value ) )
            return false;
        out.AppendReal( Quantize( scalarType, value ) );
        return true;
    }

    // the integer types
    if ( CUsdTextToken::TYPE_NUMBER != token.GetType() || !IsIntegerLiteral( token.GetText() ) )
        return m_stream.Fail( "Expected an integer but found " + token.Describe() );
    bool negative = false;
    UInt64 magnitude = 0;
    const CORE::CString text = token.GetText();
    if ( !ReadIntegerMagnitude( text, negative, magnitude ) )
        return m_stream.Fail( "The integer " + text + " does not fit in 64 bits" );
    if ( 0 == magnitude )
        negative = false;
    bool fits = false;
    switch ( scalarType )
    {
        case CUsdValue::SCALAR_UCHAR: fits = !negative && magnitude <= 255; break;
        case CUsdValue::SCALAR_INT: fits = negative ? magnitude <= 0x80000000ULL : magnitude <= 0x7FFFFFFFULL; break;
        case CUsdValue::SCALAR_UINT: fits = !negative && magnitude <= 0xFFFFFFFFULL; break;
        case CUsdValue::SCALAR_INT64: fits = negative ? magnitude <= 0x8000000000000000ULL : magnitude <= 0x7FFFFFFFFFFFFFFFULL; break;
        default: fits = !negative; break; // uint64
    }
    if ( !fits )
        return m_stream.Fail( "The integer " + text + " is out of the range of its type" );
    m_stream.Take();
    out.AppendInt( (Int64) ( negative ? ( 0ULL - magnitude ) : magnitude ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseTuple( CUsdValue::EScalarType scalarType, UInt32 count, CUsdValue& out )
{GUCEF_TRACE;

    if ( !m_stream.ExpectPunctuation( '(' ) )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( i > 0 && !m_stream.ExpectPunctuation( ',' ) )
            return false;
        if ( !ParseScalar( scalarType, out ) )
            return false;
    }
    m_stream.AcceptPunctuation( ',' );
    return m_stream.ExpectPunctuation( ')' );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseElement( const CUsdTextTypeName& type, CUsdValue& out )
{GUCEF_TRACE;

    switch ( type.GetShape() )
    {
        case CUsdValue::SHAPE_SCALAR:
            return ParseScalar( type.GetScalarType(), out );
        case CUsdValue::SHAPE_VECTOR:
        case CUsdValue::SHAPE_QUATERNION:
            return ParseTuple( type.GetScalarType(), type.GetDimension(), out );
        default:
        {
            // a matrix is a tuple of row tuples
            const UInt32 dimension = type.GetDimension();
            if ( !m_stream.ExpectPunctuation( '(' ) )
                return false;
            for ( UInt32 row=0; row<dimension; ++row )
            {
                if ( row > 0 && !m_stream.ExpectPunctuation( ',' ) )
                    return false;
                if ( !ParseTuple( type.GetScalarType(), dimension, out ) )
                    return false;
            }
            m_stream.AcceptPunctuation( ',' );
            return m_stream.ExpectPunctuation( ')' );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseStringLike( CUsdValue::EKind kind, CUsdValue& out, bool append )
{GUCEF_TRACE;

    const CUsdTextToken& token = m_stream.Peek();
    const CUsdTextToken::EType expected = CUsdValue::KIND_ASSET_PATH == kind ? CUsdTextToken::TYPE_ASSET : CUsdTextToken::TYPE_STRING;
    // a token may also be written as a bare word
    const bool isBareToken = CUsdValue::KIND_TOKEN == kind && CUsdTextToken::TYPE_IDENTIFIER == token.GetType();
    if ( expected != token.GetType() && !isBareToken )
        return m_stream.Fail( "Expected " + CORE::CString( CUsdTextToken::TYPE_ASSET == expected ? "an asset reference" : "a string" ) + " but found " + token.Describe() );
    const CORE::CString text = token.GetText();
    m_stream.Take();
    if ( append )
        out.AppendString( text );
    else
        out.SetString( kind, text );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseTypedValue( const CUsdTextTypeName& type, CUsdValue& out )
{GUCEF_TRACE;

    CUsdValue::EKind stringKind = CUsdValue::KIND_NONE;
    switch ( type.GetFamily() )
    {
        case CUsdTextTypeName::FAMILY_NUMERIC:
        {
            out.SetNumeric( type.GetScalarType(), type.GetShape(), type.GetDimension(), type.IsArray() );
            if ( !type.IsArray() )
                return ParseElement( type, out );
            if ( !m_stream.ExpectPunctuation( '[' ) || !m_stream.EnterNesting() )
                return false;
            while ( !m_stream.Peek().IsPunctuation( ']' ) )
            {
                if ( !ParseElement( type, out ) )
                    return false;
                if ( !m_stream.AcceptPunctuation( ',' ) )
                    break;
            }
            m_stream.LeaveNesting();
            return m_stream.ExpectPunctuation( ']' );
        }
        case CUsdTextTypeName::FAMILY_STRING: stringKind = CUsdValue::KIND_STRING; break;
        case CUsdTextTypeName::FAMILY_TOKEN: stringKind = CUsdValue::KIND_TOKEN; break;
        case CUsdTextTypeName::FAMILY_ASSET: stringKind = CUsdValue::KIND_ASSET_PATH; break;
        case CUsdTextTypeName::FAMILY_PATH_EXPRESSION: stringKind = CUsdValue::KIND_PATH_EXPRESSION; break;
        case CUsdTextTypeName::FAMILY_DICTIONARY:
            return type.IsArray() ? m_stream.Fail( "An array of dictionaries is not a value type" ) : ParseDictionary( out );
        default:
            return m_stream.Fail( "A value of an opaque type cannot be written" );
    }
    if ( !type.IsArray() )
        return ParseStringLike( stringKind, out, false );
    out.SetStringArray( stringKind );
    if ( !m_stream.ExpectPunctuation( '[' ) || !m_stream.EnterNesting() )
        return false;
    while ( !m_stream.Peek().IsPunctuation( ']' ) )
    {
        if ( !ParseStringLike( stringKind, out, true ) )
            return false;
        if ( !m_stream.AcceptPunctuation( ',' ) )
            break;
    }
    m_stream.LeaveNesting();
    return m_stream.ExpectPunctuation( ']' );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseDictionaryEntry( GUCEF::map< CORE::CString, CUsdValue >& entries )
{GUCEF_TRACE;

    CORE::CString typeName;
    if ( !m_stream.TakeIdentifier( typeName ) )
        return false;
    const bool isNested = "dictionary" == typeName;
    bool isArray = false;
    if ( !isNested && m_stream.Peek().IsPunctuation( '[' ) )
    {
        m_stream.Take();
        if ( !m_stream.ExpectPunctuation( ']' ) )
            return false;
        isArray = true;
    }
    const CUsdTextToken& keyToken = m_stream.Peek();
    if ( CUsdTextToken::TYPE_STRING != keyToken.GetType() && CUsdTextToken::TYPE_IDENTIFIER != keyToken.GetType() )
        return m_stream.Fail( "Expected the key of a dictionary entry but found " + keyToken.Describe() );
    const CORE::CString key = keyToken.GetText();
    m_stream.Take();
    if ( !m_stream.ExpectPunctuation( '=' ) )
        return false;
    CUsdValue value;
    if ( isNested )
    {
        if ( !ParseDictionary( value ) )
            return false;
    }
    else
    {
        CUsdTextTypeName type;
        if ( !CUsdTextTypeName::Parse( typeName + ( isArray ? "[]" : "" ), type ) )
            return m_stream.Fail( "'" + typeName + "' is not the name of a value type" );
        if ( !ParseTypedValue( type, value ) )
            return false;
    }
    entries[ key ] = value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseDictionary( CUsdValue& out )
{GUCEF_TRACE;

    if ( !m_stream.ExpectPunctuation( '{' ) || !m_stream.EnterNesting() )
        return false;
    // a dictionary is a sorted map in the file formats: the keys are in sorted order, a key given twice keeps the last value
    GUCEF::map< CORE::CString, CUsdValue > entries;
    for ( ;; )
    {
        if ( m_stream.AcceptPunctuation( ';' ) )
            continue;
        if ( m_stream.Peek().IsPunctuation( '}' ) )
            break;
        if ( !ParseDictionaryEntry( entries ) )
            return false;
    }
    m_stream.LeaveNesting();
    if ( !m_stream.ExpectPunctuation( '}' ) )
        return false;
    out.SetDictionary();
    for ( GUCEF::map< CORE::CString, CUsdValue >::const_iterator i=entries.begin(); i!=entries.end(); ++i )
        out.AddEntry( i->first, i->second );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseInferredNumber( CUsdValue& out )
{GUCEF_TRACE;

    const CORE::CString text = m_stream.Peek().GetText();
    if ( IsIntegerLiteral( text ) )
    {
        bool negative = false;
        UInt64 magnitude = 0;
        if ( ReadIntegerMagnitude( text, negative, magnitude ) && ( negative ? magnitude <= 0x8000000000000000ULL : magnitude <= 0x7FFFFFFFFFFFFFFFULL ) )
        {
            const Int64 value = (Int64) ( negative ? ( 0ULL - magnitude ) : magnitude );
            const bool isInt = value >= -2147483647LL - 1 && value <= 2147483647LL;
            out.SetNumeric( isInt ? CUsdValue::SCALAR_INT : CUsdValue::SCALAR_INT64, CUsdValue::SHAPE_SCALAR, 1, false );
            out.AppendInt( value );
            m_stream.Take();
            return true;
        }
    }
    Float64 value = 0;
    if ( !ParseReal( value ) )
        return false;
    out.SetNumeric( CUsdValue::SCALAR_DOUBLE, CUsdValue::SHAPE_SCALAR, 1, false );
    out.AppendReal( value );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseInferredArray( CUsdValue& out )
{GUCEF_TRACE;

    if ( !m_stream.ExpectPunctuation( '[' ) || !m_stream.EnterNesting() )
        return false;
    GUCEF::vector< CUsdValue > elements;
    while ( !m_stream.Peek().IsPunctuation( ']' ) )
    {
        CUsdValue element;
        if ( !ParseInferredValue( element ) )
            return false;
        elements.push_back( element );
        if ( !m_stream.AcceptPunctuation( ',' ) )
            break;
    }
    m_stream.LeaveNesting();
    if ( !m_stream.ExpectPunctuation( ']' ) )
        return false;

    // the elements have to be of one kind: strings, or numbers of one shape
    if ( elements.empty() )
    {
        out.SetStringArray( CUsdValue::KIND_STRING );
        return true;
    }
    const CUsdValue::EKind kind = elements[ 0 ].GetKind();
    for ( size_t i=0; i<elements.size(); ++i )
        if ( elements[ i ].GetKind() != kind || elements[ i ].IsArray() )
            return m_stream.Fail( "The items of a list of an unknown field are not of one kind" );
    if ( CUsdValue::KIND_NUMERIC != kind )
    {
        out.SetStringArray( kind );
        for ( size_t i=0; i<elements.size(); ++i )
            out.AppendString( elements[ i ].GetString() );
        return true;
    }
    bool allIntegers = true;
    for ( size_t i=0; i<elements.size(); ++i )
    {
        if ( elements[ i ].GetShape() != elements[ 0 ].GetShape() || elements[ i ].GetDimension() != elements[ 0 ].GetDimension() )
            return m_stream.Fail( "The items of a list of an unknown field are not of one kind" );
        allIntegers = allIntegers && elements[ i ].HasIntegerStorage();
    }
    out.SetNumeric( allIntegers ? CUsdValue::SCALAR_INT64 : CUsdValue::SCALAR_DOUBLE, elements[ 0 ].GetShape(), elements[ 0 ].GetDimension(), true );
    for ( size_t i=0; i<elements.size(); ++i )
        for ( UInt32 n=0; n<elements[ i ].GetNumberCount(); ++n )
        {
            if ( allIntegers )
                out.AppendInt( elements[ i ].GetInt( n ) );
            else
                out.AppendReal( elements[ i ].HasIntegerStorage() ? (Float64) elements[ i ].GetInt( n ) : elements[ i ].GetReal( n ) );
        }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseInferredValue( CUsdValue& out )
{GUCEF_TRACE;

    const CUsdTextToken& token = m_stream.Peek();
    switch ( token.GetType() )
    {
        case CUsdTextToken::TYPE_STRING:
            return ParseStringLike( CUsdValue::KIND_STRING, out, false );
        case CUsdTextToken::TYPE_ASSET:
            return ParseStringLike( CUsdValue::KIND_ASSET_PATH, out, false );
        case CUsdTextToken::TYPE_PATH:
        {
            const CORE::CString text = token.GetText();
            m_stream.Take();
            out.SetString( CUsdValue::KIND_PATH, text );
            return true;
        }
        case CUsdTextToken::TYPE_NUMBER:
            return ParseInferredNumber( out );
        case CUsdTextToken::TYPE_IDENTIFIER:
        {
            if ( token.IsIdentifier( "true" ) || token.IsIdentifier( "false" ) )
            {
                const bool value = token.IsIdentifier( "true" );
                m_stream.Take();
                out.SetNumeric( CUsdValue::SCALAR_BOOL, CUsdValue::SHAPE_SCALAR, 1, false );
                out.AppendInt( value ? 1 : 0 );
                return true;
            }
            return ParseStringLike( CUsdValue::KIND_TOKEN, out, false );
        }
        case CUsdTextToken::TYPE_PUNCTUATION:
        {
            if ( token.IsPunctuation( '{' ) )
                return ParseDictionary( out );
            if ( token.IsPunctuation( '[' ) )
                return ParseInferredArray( out );
            if ( token.IsPunctuation( '(' ) )
            {
                m_stream.Take();
                GUCEF::vector< Float64 > numbers;
                while ( !m_stream.Peek().IsPunctuation( ')' ) )
                {
                    Float64 value = 0;
                    if ( !ParseReal( value ) )
                        return false;
                    numbers.push_back( value );
                    if ( !m_stream.AcceptPunctuation( ',' ) )
                        break;
                }
                if ( !m_stream.ExpectPunctuation( ')' ) )
                    return false;
                if ( numbers.size() < 2 || numbers.size() > 4 )
                    return m_stream.Fail( "A tuple of an unknown field has 2 to 4 numbers" );
                out.SetNumeric( CUsdValue::SCALAR_DOUBLE, CUsdValue::SHAPE_VECTOR, (UInt32) numbers.size(), false );
                for ( size_t i=0; i<numbers.size(); ++i )
                    out.AppendReal( numbers[ i ] );
                return true;
            }
            break;
        }
        default:
            break;
    }
    return m_stream.Fail( "Expected a value but found " + token.Describe() );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseTimeSamples( const CUsdTextTypeName& type, CUsdValue& out )
{GUCEF_TRACE;

    if ( !m_stream.ExpectPunctuation( '{' ) )
        return false;
    // time samples are a sorted map: the times are in order, a time given twice keeps the last value
    GUCEF::vector< Float64 > times;
    GUCEF::vector< CUsdValue > values;
    while ( !m_stream.Peek().IsPunctuation( '}' ) )
    {
        Float64 time = 0;
        if ( !ParseReal( time ) || !m_stream.ExpectPunctuation( ':' ) )
            return false;
        CUsdValue value;
        if ( IsKeyword( m_stream.Peek(), "None" ) )
        {
            m_stream.Take();
            value.SetBlock();
        }
        else
        if ( IsKeyword( m_stream.Peek(), "edit" ) )
            return m_stream.Fail( "An array edit as a time sample is not supported" );
        else
        if ( !ParseTypedValue( type, value ) )
            return false;
        size_t at = 0;
        while ( at < times.size() && times[ at ] < time )
            ++at;
        if ( at < times.size() && times[ at ] == time )
            values[ at ] = value;
        else
        {
            times.insert( times.begin() + at, time );
            values.insert( values.begin() + at, value );
        }
        if ( !m_stream.AcceptPunctuation( ',' ) )
            break;
    }
    if ( !m_stream.ExpectPunctuation( '}' ) )
        return false;
    out.SetTimeSamples();
    for ( size_t i=0; i<times.size(); ++i )
        out.AddTimeSample( times[ i ], values[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseNameList( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    CORE::CString name;
    if ( m_stream.Peek().GetType() == CUsdTextToken::TYPE_STRING )
    {
        if ( !m_stream.TakeString( name ) )
            return false;
        names.push_back( name );
        return true;
    }
    if ( !m_stream.ExpectPunctuation( '[' ) )
        return false;
    while ( !m_stream.Peek().IsPunctuation( ']' ) )
    {
        if ( !m_stream.TakeString( name ) )
            return false;
        names.push_back( name );
        if ( !m_stream.AcceptPunctuation( ',' ) )
            break;
    }
    return m_stream.ExpectPunctuation( ']' );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdTextValueParser::MakeAbsolutePath( const CUsdPath& anchor, const CORE::CString& text )
{GUCEF_TRACE;

    const char* data = text.C_String();
    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( 0 == length || '/' == data[ 0 ] )
        return text;
    CUsdPath path = anchor;
    UInt32 at = 0;
    while ( at + 1 < length && '.' == data[ at ] && '.' == data[ at + 1 ] )
    {
        path = path.GetParentPath();
        at += 2;
        if ( at < length && '/' == data[ at ] )
            ++at;
    }
    if ( at < length && '.' == data[ at ] )
        return path.AppendProperty( CORE::CString( data + at + 1, length - at - 1 ) ).GetText();
    if ( at >= length )
        return path.GetText();
    // the rest is a path of child prims, possibly ending in a property
    const CORE::CString rest( data + at, length - at );
    return path.IsAbsoluteRoot() ? CORE::CString( "/" ) + rest : path.GetText() + "/" + rest;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParsePathList( const CUsdPath& anchor, CORE::CString::StringVector& paths )
{GUCEF_TRACE;

    const CUsdTextToken& token = m_stream.Peek();
    if ( IsKeyword( token, "None" ) )
    {
        m_stream.Take();
        return true;
    }
    if ( CUsdTextToken::TYPE_PATH == token.GetType() )
    {
        paths.push_back( MakeAbsolutePath( anchor, token.GetText() ) );
        m_stream.Take();
        return true;
    }
    if ( !m_stream.ExpectPunctuation( '[' ) )
        return false;
    while ( !m_stream.Peek().IsPunctuation( ']' ) )
    {
        if ( CUsdTextToken::TYPE_PATH != m_stream.Peek().GetType() )
            return m_stream.Fail( "Expected a scene path but found " + m_stream.Peek().Describe() );
        paths.push_back( MakeAbsolutePath( anchor, m_stream.Peek().GetText() ) );
        m_stream.Take();
        if ( !m_stream.AcceptPunctuation( ',' ) )
            break;
    }
    return m_stream.ExpectPunctuation( ']' );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseLayerOffset( Float64& offset, Float64& scale )
{GUCEF_TRACE;

    if ( !m_stream.ExpectPunctuation( '(' ) )
        return false;
    while ( !m_stream.Peek().IsPunctuation( ')' ) )
    {
        if ( m_stream.AcceptPunctuation( ';' ) || m_stream.AcceptPunctuation( ',' ) )
            continue;
        CORE::CString key;
        if ( !m_stream.TakeIdentifier( key ) )
            return false;
        if ( "offset" != key && "scale" != key )
            return m_stream.Fail( "Expected offset or scale but found '" + key + "'" );
        Float64 value = 0;
        if ( !m_stream.ExpectPunctuation( '=' ) || !ParseReal( value ) )
            return false;
        ( "offset" == key ? offset : scale ) = value;
    }
    return m_stream.ExpectPunctuation( ')' );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseReference( bool isPayload, CUsdValue& out )
{GUCEF_TRACE;

    CORE::CString assetPath;
    CORE::CString primPath;
    const CUsdTextToken& token = m_stream.Peek();
    if ( CUsdTextToken::TYPE_ASSET == token.GetType() )
    {
        assetPath = token.GetText();
        m_stream.Take();
        if ( CUsdTextToken::TYPE_PATH == m_stream.Peek().GetType() )
        {
            primPath = m_stream.Peek().GetText();
            m_stream.Take();
        }
    }
    else
    if ( CUsdTextToken::TYPE_PATH == token.GetType() )
    {
        primPath = token.GetText();
        m_stream.Take();
    }
    else
        return m_stream.Fail( "Expected an asset reference or a scene path but found " + token.Describe() );

    Float64 offset = 0;
    Float64 scale = 1;
    CUsdValue customData;
    customData.SetDictionary();
    if ( m_stream.AcceptPunctuation( '(' ) )
    {
        while ( !m_stream.Peek().IsPunctuation( ')' ) )
        {
            if ( m_stream.AcceptPunctuation( ';' ) || m_stream.AcceptPunctuation( ',' ) )
                continue;
            CORE::CString key;
            if ( !m_stream.TakeIdentifier( key ) || !m_stream.ExpectPunctuation( '=' ) )
                return false;
            if ( "customData" == key && !isPayload )
            {
                if ( !ParseDictionary( customData ) )
                    return false;
            }
            else
            if ( "offset" == key || "scale" == key )
            {
                Float64 value = 0;
                if ( !ParseReal( value ) )
                    return false;
                ( "offset" == key ? offset : scale ) = value;
            }
            else
                return m_stream.Fail( "Expected offset or scale but found '" + key + "'" );
        }
        if ( !m_stream.ExpectPunctuation( ')' ) )
            return false;
    }
    out.SetReference( isPayload ? CUsdValue::KIND_PAYLOAD : CUsdValue::KIND_REFERENCE, assetPath, primPath, offset, scale );
    if ( !isPayload )
        out.SetCustomData( customData );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::ParseReferenceList( bool isPayload, GUCEF::vector< CUsdValue >& items )
{GUCEF_TRACE;

    if ( IsKeyword( m_stream.Peek(), "None" ) )
    {
        m_stream.Take();
        return true;
    }
    if ( !m_stream.AcceptPunctuation( '[' ) )
    {
        CUsdValue item;
        if ( !ParseReference( isPayload, item ) )
            return false;
        items.push_back( item );
        return true;
    }
    while ( !m_stream.Peek().IsPunctuation( ']' ) )
    {
        CUsdValue item;
        if ( !ParseReference( isPayload, item ) )
            return false;
        items.push_back( item );
        if ( !m_stream.AcceptPunctuation( ',' ) )
            break;
    }
    return m_stream.ExpectPunctuation( ']' );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextValueParser::SkipBraces( void )
{GUCEF_TRACE;

    if ( !m_stream.ExpectPunctuation( '{' ) )
        return false;
    UInt32 depth = 1;
    while ( depth > 0 )
    {
        const CUsdTextToken& token = m_stream.Peek();
        if ( token.IsEnd() )
            return m_stream.Fail( "A block is not closed" );
        if ( token.IsPunctuation( '{' ) )
            ++depth;
        else
        if ( token.IsPunctuation( '}' ) )
            --depth;
        m_stream.Take();
    }
    return true;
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
