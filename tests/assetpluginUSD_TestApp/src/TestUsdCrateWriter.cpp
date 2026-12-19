/*
 *  assetpluginUSD_TestApp: Test application for the USD plugin of the asset converter (assetpluginUSD)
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

#include "dvcppstringutils.h"

#include "gucefMATH_CFloat16.h"

#include "TestUsdCrateWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::USD;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 NoIndex = 0xFFFFFFFF;

/** The value representation: bit 63 array, 62 inlined, 61 compressed, 60 array edit, bits 48 to 55 the type, the low 48 bits the payload */
static UInt64
MakeRep( UInt32 type, bool isInlined, bool isArray, bool isCompressed, UInt64 payload )
{GUCEF_TRACE;

    UInt64 rep = ( (UInt64) type << 48 ) | ( payload & 0xFFFFFFFFFFFFULL );
    if ( isArray ) rep |= (UInt64) 1 << 63;
    if ( isInlined ) rep |= (UInt64) 1 << 62;
    if ( isCompressed ) rep |= (UInt64) 1 << 61;
    return rep;
}

/*-------------------------------------------------------------------------*/

/** The crate type number of a numeric value */
static UInt32
NumericTypeNumber( const CUsdValue& value )
{GUCEF_TRACE;

    const UInt32 dimension = value.GetDimension();
    switch ( value.GetShape() )
    {
        case CUsdValue::SHAPE_MATRIX: return 13 + ( dimension - 2 );
        case CUsdValue::SHAPE_QUATERNION:
            return CUsdValue::SCALAR_DOUBLE == value.GetScalarType() ? 16 : ( CUsdValue::SCALAR_FLOAT == value.GetScalarType() ? 17 : 18 );
        case CUsdValue::SHAPE_VECTOR:
        {
            UInt32 precision = 0;
            switch ( value.GetScalarType() )
            {
                case CUsdValue::SCALAR_FLOAT: precision = 1; break;
                case CUsdValue::SCALAR_HALF: precision = 2; break;
                case CUsdValue::SCALAR_INT: precision = 3; break;
                default: break;
            }
            return 19 + ( dimension - 2 ) * 4 + precision;
        }
        default:
            break;
    }
    switch ( value.GetScalarType() )
    {
        case CUsdValue::SCALAR_BOOL: return 1;
        case CUsdValue::SCALAR_UCHAR: return 2;
        case CUsdValue::SCALAR_INT: return 3;
        case CUsdValue::SCALAR_UINT: return 4;
        case CUsdValue::SCALAR_INT64: return 5;
        case CUsdValue::SCALAR_UINT64: return 6;
        case CUsdValue::SCALAR_HALF: return 7;
        case CUsdValue::SCALAR_FLOAT: return 8;
        case CUsdValue::SCALAR_TIMECODE: return 56;
        default: return 9;
    }
}

/*-------------------------------------------------------------------------*/

static UInt32
ComponentSize( CUsdValue::EScalarType scalar )
{GUCEF_TRACE;

    switch ( scalar )
    {
        case CUsdValue::SCALAR_BOOL:
        case CUsdValue::SCALAR_UCHAR: return 1;
        case CUsdValue::SCALAR_HALF: return 2;
        case CUsdValue::SCALAR_INT:
        case CUsdValue::SCALAR_UINT:
        case CUsdValue::SCALAR_FLOAT: return 4;
        default: return 8;
    }
}

/*-------------------------------------------------------------------------*/

static UInt32
FloatBits( Float64 value )
{GUCEF_TRACE;

    const Float32 narrow = (Float32) value;
    UInt32 bits = 0;
    memcpy( &bits, &narrow, sizeof( bits ) );
    return bits;
}

/*-------------------------------------------------------------------------*/

/** Appends one component as the type stores it */
static void
AppendComponent( TByteVector& out, const CUsdValue& value, UInt32 index )
{GUCEF_TRACE;

    switch ( value.GetScalarType() )
    {
        case CUsdValue::SCALAR_BOOL:
        case CUsdValue::SCALAR_UCHAR: AppendU8( out, (UInt8) value.GetInt( index ) ); break;
        case CUsdValue::SCALAR_INT:
        case CUsdValue::SCALAR_UINT: AppendU32( out, (UInt32) value.GetInt( index ) ); break;
        case CUsdValue::SCALAR_INT64:
        case CUsdValue::SCALAR_UINT64: AppendU64( out, (UInt64) value.GetInt( index ) ); break;
        case CUsdValue::SCALAR_HALF: AppendU16( out, MATH::CFloat16::FromFloat32( (Float32) value.GetReal( index ) ).GetBits() ); break;
        case CUsdValue::SCALAR_FLOAT: AppendU32( out, FloatBits( value.GetReal( index ) ) ); break;
        default: AppendDouble( out, value.GetReal( index ) ); break;
    }
}

/*-------------------------------------------------------------------------*/

/** Appends the elements [from, to) of a numeric value; a quaternion is written with its imaginary part first */
static void
AppendElements( TByteVector& out, const CUsdValue& value, UInt32 from, UInt32 to )
{GUCEF_TRACE;

    const UInt32 tuple = value.GetTupleSize();
    for ( UInt32 e=from; e<to; ++e )
    {
        if ( CUsdValue::SHAPE_QUATERNION == value.GetShape() )
        {
            AppendComponent( out, value, e * tuple + 1 );
            AppendComponent( out, value, e * tuple + 2 );
            AppendComponent( out, value, e * tuple + 3 );
            AppendComponent( out, value, e * tuple + 0 );
            continue;
        }
        for ( UInt32 c=0; c<tuple; ++c )
            AppendComponent( out, value, e * tuple + c );
    }
}

/*-------------------------------------------------------------------------*/

static bool
IsSmallWholeNumber( Float64 value )
{GUCEF_TRACE;

    return value >= -128.0 && value <= 127.0 && value == (Float64) (Int32) value;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestCrateWriter::CTestCrateWriter( void )
    : m_minor( 8 )
    , m_patch( 0 )
    , m_inlining( true )
    , m_compressedArrays( true )
    , m_chunkSize( 0 )
    , m_literalOnly( false )
    , m_codesUsed( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTestCrateWriter::SetVersion( UInt8 minor, UInt8 patch )
{GUCEF_TRACE;

    m_minor = minor;
    m_patch = patch;
}

/*-------------------------------------------------------------------------*/

void
CTestCrateWriter::SetInlining( bool inlining )
{GUCEF_TRACE;

    m_inlining = inlining;
}

/*-------------------------------------------------------------------------*/

void
CTestCrateWriter::SetCompressedArrays( bool compressed )
{GUCEF_TRACE;

    m_compressedArrays = compressed;
}

/*-------------------------------------------------------------------------*/

void
CTestCrateWriter::SetChunkSize( UInt32 chunkSize )
{GUCEF_TRACE;

    m_chunkSize = chunkSize;
}

/*-------------------------------------------------------------------------*/

void
CTestCrateWriter::SetLiteralOnlyBlocks( bool literalOnly )
{GUCEF_TRACE;

    m_literalOnly = literalOnly;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestCrateWriter::GetIntegerCodesUsed( void ) const
{GUCEF_TRACE;

    return m_codesUsed;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::Fail( const CORE::CString& message )
{GUCEF_TRACE;

    if ( m_error.IsNULLOrEmpty() )
        m_error = message;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::IsVersionBelow( UInt32 minor, UInt32 patch ) const
{GUCEF_TRACE;

    return m_minor != minor ? m_minor < minor : m_patch < patch;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestCrateWriter::Token( const CORE::CString& text )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, UInt32 >::const_iterator found = m_tokenIndex.find( text );
    if ( found != m_tokenIndex.end() )
        return found->second;
    const UInt32 index = (UInt32) m_tokens.size();
    m_tokens.push_back( text );
    m_tokenIndex[ text ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestCrateWriter::String( const CORE::CString& text )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, UInt32 >::const_iterator found = m_stringIndex.find( text );
    if ( found != m_stringIndex.end() )
        return found->second;
    const UInt32 index = (UInt32) m_strings.size();
    m_strings.push_back( Token( text ) );
    m_stringIndex[ text ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

/** The elements of a path text: the kind ('p' prim, 'P' property, 'e' variant selection or target) and the name */
static void
SplitPath( const CORE::CString& path, GUCEF::vector< char >& kinds, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    const char* text = path.C_String();
    const size_t length = path.ByteSize() > 0 ? path.ByteSize() - 1 : 0;
    size_t i = 0;
    while ( i < length )
    {
        const char c = text[ i ];
        if ( '{' == c || '[' == c )
        {
            // a variant selection ends at the closing brace, a target at the matching bracket
            const char close = '{' == c ? '}' : ']';
            size_t depth = 0;
            size_t j = i;
            for ( ; j<length; ++j )
            {
                if ( text[ j ] == c ) ++depth;
                if ( text[ j ] == close && 0 == --depth ) break;
            }
            kinds.push_back( 'e' );
            names.push_back( CORE::CString( text + i, (UInt32) ( j + 1 - i ) ) );
            i = j + 1;
            continue;
        }
        const bool isProperty = '.' == c;
        if ( '/' == c || '.' == c )
            ++i;
        size_t j = i;
        while ( j < length && '/' != text[ j ] && '{' != text[ j ] && '[' != text[ j ] && !( '.' == text[ j ] && !isProperty ) )
            ++j;
        kinds.push_back( isProperty ? 'P' : 'p' );
        names.push_back( CORE::CString( text + i, (UInt32) ( j - i ) ) );
        i = j;
    }
}

/*-------------------------------------------------------------------------*/

/** The path of an element below its parent */
static CORE::CString
JoinPath( const CORE::CString& parent, char kind, const CORE::CString& name )
{GUCEF_TRACE;

    if ( 'P' == kind )
        return parent + "." + name;
    if ( 'e' == kind )
        return parent + name;
    // a prim name: after the closing brace of a variant selection it follows directly
    if ( "/" == parent )
        return "/" + name;
    return ( parent.C_String()[ parent.ByteSize() - 2 ] == '}' ? parent : parent + "/" ) + name;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestCrateWriter::Path( const CORE::CString& text )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, UInt32 >::const_iterator found = m_pathIndex.find( text );
    if ( found != m_pathIndex.end() )
        return found->second;
    // the parents of a path are paths of the table as well
    if ( text != "/" )
    {
        GUCEF::vector< char > kinds;
        CORE::CString::StringVector names;
        SplitPath( text, kinds, names );
        CORE::CString parent = "/";
        for ( size_t i=0; i+1<names.size(); ++i )
        {
            parent = JoinPath( parent, kinds[ i ], names[ i ] );
            Path( parent );
        }
    }
    const UInt32 index = (UInt32) m_paths.size();
    m_paths.push_back( text );
    m_pathIndex[ text ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestCrateWriter::FilePosition( void ) const
{GUCEF_TRACE;

    // the value data follow the 88 byte bootstrap
    return 88 + m_values.size();
}

/*-------------------------------------------------------------------------*/

void
CTestCrateWriter::AppendArraySize( UInt64 count )
{GUCEF_TRACE;

    // below 0.5.0 an array has its rank first; below 0.7.0 the size has 32 bits
    if ( IsVersionBelow( 5, 0 ) )
        AppendU32( m_values, 1 );
    if ( IsVersionBelow( 7, 0 ) )
        AppendU32( m_values, (UInt32) count );
    else
        AppendU64( m_values, count );
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::AppendCompressedIntegers32( const GUCEF::vector< UInt32 >& values, TByteVector& out )
{GUCEF_TRACE;

    TByteVector packed;
    if ( !CompressIntegers32( values, m_literalOnly, packed, &m_codesUsed ) )
        return Fail( "The integers cannot be compressed: the lz4-block codec is not loaded" );
    // chunked blocks were asked for: redo the data with the chunk size
    if ( m_chunkSize > 0 )
    {
        TByteVector encoded;
        EncodeIntegers32( values, encoded );
        packed.clear();
        if ( !FastCompress( encoded.empty() ? GUCEF_NULL : &encoded[ 0 ], encoded.size(), m_chunkSize, m_literalOnly, packed ) )
            return Fail( "The integers cannot be compressed: the lz4-block codec is not loaded" );
    }
    AppendU64( out, packed.size() );
    AppendBytes( out, &packed[ 0 ], packed.size() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::AppendCompressedIntegers64( const GUCEF::vector< UInt64 >& values, TByteVector& out )
{GUCEF_TRACE;

    TByteVector packed;
    if ( !CompressIntegers64( values, m_literalOnly, packed, &m_codesUsed ) )
        return Fail( "The integers cannot be compressed: the lz4-block codec is not loaded" );
    AppendU64( out, packed.size() );
    AppendBytes( out, &packed[ 0 ], packed.size() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeNumeric( const CUsdValue& value, UInt64& rep )
{GUCEF_TRACE;

    const UInt32 type = NumericTypeNumber( value );
    if ( 56 == type && IsVersionBelow( 9, 0 ) )
        return Fail( "A timecode needs crate version 0.9.0" );
    const CUsdValue::EScalarType scalar = value.GetScalarType();
    const UInt32 tuple = value.GetTupleSize();

    if ( value.IsArray() )
    {
        const UInt32 count = value.GetElementCount();
        if ( 0 == count )
        {
            rep = MakeRep( type, false, true, false, 0 );
            return true;
        }
        const UInt64 at = FilePosition();
        bool compressed = false;
        const bool isScalarShape = CUsdValue::SHAPE_SCALAR == value.GetShape();
        const bool isInteger = isScalarShape && ( CUsdValue::SCALAR_INT == scalar || CUsdValue::SCALAR_UINT == scalar || CUsdValue::SCALAR_INT64 == scalar || CUsdValue::SCALAR_UINT64 == scalar );
        const bool isReal = isScalarShape && ( CUsdValue::SCALAR_HALF == scalar || CUsdValue::SCALAR_FLOAT == scalar || CUsdValue::SCALAR_DOUBLE == scalar );
        if ( 0 == count || !m_compressedArrays || count < 16 )
        {
            // not compressed
        }
        else
        if ( isInteger && !IsVersionBelow( 5, 0 ) )
            compressed = true;
        else
        if ( isReal && !IsVersionBelow( 6, 0 ) )
        {
            // the integer form when every value is a whole number of 32 bits, else a table of the values when there are few, else raw
            bool allWhole = true;
            GUCEF::vector< Float64 > distinct;
            for ( UInt32 i=0; i<count; ++i )
            {
                const Float64 v = value.GetReal( i );
                allWhole = allWhole && v == (Float64) (Int32) v && v >= -2147483648.0 && v <= 2147483647.0;
                bool known = false;
                for ( size_t d=0; d<distinct.size(); ++d )
                    known = known || distinct[ d ] == v;
                if ( !known )
                    distinct.push_back( v );
            }
            if ( allWhole )
            {
                AppendArraySize( count );
                AppendU8( m_values, 'i' );
                GUCEF::vector< UInt32 > ints;
                for ( UInt32 i=0; i<count; ++i )
                    ints.push_back( (UInt32) (Int32) value.GetReal( i ) );
                if ( !AppendCompressedIntegers32( ints, m_values ) )
                    return false;
                rep = MakeRep( type, false, true, true, at );
                return true;
            }
            if ( distinct.size() <= 6 )
            {
                AppendArraySize( count );
                AppendU8( m_values, 't' );
                AppendU32( m_values, (UInt32) distinct.size() );
                CUsdValue table;
                table.SetNumeric( scalar, CUsdValue::SHAPE_SCALAR, 1, true );
                for ( size_t d=0; d<distinct.size(); ++d )
                    table.AppendReal( distinct[ d ] );
                AppendElements( m_values, table, 0, (UInt32) distinct.size() );
                GUCEF::vector< UInt32 > indexes;
                for ( UInt32 i=0; i<count; ++i )
                    for ( size_t d=0; d<distinct.size(); ++d )
                        if ( distinct[ d ] == value.GetReal( i ) )
                            indexes.push_back( (UInt32) d );
                if ( !AppendCompressedIntegers32( indexes, m_values ) )
                    return false;
                rep = MakeRep( type, false, true, true, at );
                return true;
            }
        }
        AppendArraySize( count );
        if ( compressed )
        {
            if ( ComponentSize( scalar ) == 4 )
            {
                GUCEF::vector< UInt32 > ints;
                for ( UInt32 i=0; i<count; ++i )
                    ints.push_back( (UInt32) value.GetInt( i ) );
                if ( !AppendCompressedIntegers32( ints, m_values ) )
                    return false;
            }
            else
            {
                GUCEF::vector< UInt64 > ints;
                for ( UInt32 i=0; i<count; ++i )
                    ints.push_back( (UInt64) value.GetInt( i ) );
                if ( !AppendCompressedIntegers64( ints, m_values ) )
                    return false;
            }
        }
        else
            AppendElements( m_values, value, 0, count );
        rep = MakeRep( type, false, true, compressed, at );
        return true;
    }

    // a single value: inlined when it fits
    if ( m_inlining && CUsdValue::SHAPE_QUATERNION != value.GetShape() )
    {
        bool inlined = false;
        UInt64 payload = 0;
        if ( CUsdValue::SHAPE_VECTOR == value.GetShape() )
        {
            inlined = true;
            for ( UInt32 c=0; c<tuple; ++c )
            {
                const Float64 v = value.HasIntegerStorage() ? (Float64) value.GetInt( c ) : value.GetReal( c );
                inlined = inlined && IsSmallWholeNumber( v );
                payload |= (UInt64) ( (UInt8) (Int8) (Int32) v ) << ( 8 * c );
            }
        }
        else
        if ( CUsdValue::SHAPE_MATRIX == value.GetShape() )
        {
            inlined = true;
            const UInt32 dimension = value.GetDimension();
            for ( UInt32 r=0; r<dimension; ++r )
                for ( UInt32 c=0; c<dimension; ++c )
                {
                    const Float64 v = value.GetReal( r * dimension + c );
                    if ( r == c )
                    {
                        inlined = inlined && IsSmallWholeNumber( v );
                        payload |= (UInt64) ( (UInt8) (Int8) (Int32) v ) << ( 8 * r );
                    }
                    else
                        inlined = inlined && 0.0 == v;
                }
        }
        else
        {
            switch ( scalar )
            {
                case CUsdValue::SCALAR_BOOL: case CUsdValue::SCALAR_UCHAR: payload = (UInt64) ( value.GetInt( 0 ) & 0xFF ); inlined = true; break;
                case CUsdValue::SCALAR_INT: payload = (UInt32) value.GetInt( 0 ); inlined = true; break;
                case CUsdValue::SCALAR_UINT: payload = (UInt32) value.GetInt( 0 ); inlined = true; break;
                case CUsdValue::SCALAR_INT64: inlined = value.GetInt( 0 ) >= -2147483647LL - 1 && value.GetInt( 0 ) <= 2147483647LL; payload = (UInt32) value.GetInt( 0 ); break;
                case CUsdValue::SCALAR_UINT64: inlined = (UInt64) value.GetInt( 0 ) <= 0xFFFFFFFFULL; payload = (UInt32) value.GetInt( 0 ); break;
                case CUsdValue::SCALAR_HALF: payload = MATH::CFloat16::FromFloat32( (Float32) value.GetReal( 0 ) ).GetBits(); inlined = true; break;
                case CUsdValue::SCALAR_FLOAT: payload = FloatBits( value.GetReal( 0 ) ); inlined = true; break;
                default:
                {
                    const Float64 v = value.GetReal( 0 );
                    inlined = v == v && (Float64) (Float32) v == v;
                    payload = FloatBits( v );
                    break;
                }
            }
        }
        if ( inlined )
        {
            rep = MakeRep( type, true, false, false, payload );
            return true;
        }
    }
    const UInt64 at = FilePosition();
    AppendElements( m_values, value, 0, 1 );
    rep = MakeRep( type, false, false, false, at );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeStringLike( const CUsdValue& value, UInt64& rep )
{GUCEF_TRACE;

    UInt32 type = 11;
    bool useStrings = false;
    switch ( value.GetKind() )
    {
        case CUsdValue::KIND_STRING: type = 10; useStrings = true; break;
        case CUsdValue::KIND_ASSET_PATH: type = 12; break;
        case CUsdValue::KIND_PATH_EXPRESSION:
            if ( IsVersionBelow( 10, 0 ) )
                return Fail( "A path expression needs crate version 0.10.0" );
            type = 57;
            useStrings = true;
            break;
        default: break;
    }
    if ( value.IsArray() )
    {
        const UInt32 count = value.GetElementCount();
        if ( 0 == count )
        {
            rep = MakeRep( type, false, true, false, 0 );
            return true;
        }
        const UInt64 at = FilePosition();
        AppendArraySize( count );
        for ( UInt32 i=0; i<count; ++i )
            AppendU32( m_values, useStrings ? String( value.GetString( i ) ) : Token( value.GetString( i ) ) );
        rep = MakeRep( type, false, true, false, at );
        return true;
    }
    rep = MakeRep( type, true, false, false, useStrings ? String( value.GetString( 0 ) ) : Token( value.GetString( 0 ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeNested( const CUsdValue& value )
{GUCEF_TRACE;

    // an offset to the representation, the data of the value in between, then the representation
    const size_t offsetAt = m_values.size();
    AppendU64( m_values, 0 );
    UInt64 rep = 0;
    if ( !EncodeValue( value, rep ) )
        return false;
    const size_t repAt = m_values.size();
    AppendU64( m_values, rep );
    PatchU64( m_values, offsetAt, (UInt64) ( repAt - offsetAt ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeDictionaryBody( const CUsdValue& value )
{GUCEF_TRACE;

    AppendU64( m_values, value.GetEntryCount() );
    for ( UInt32 i=0; i<value.GetEntryCount(); ++i )
    {
        AppendU32( m_values, String( value.GetEntryKey( i ) ) );
        if ( !EncodeNested( value.GetEntryValue( i ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeReferenceBody( const CUsdValue& value, bool isPayload )
{GUCEF_TRACE;

    AppendU32( m_values, String( value.GetAssetPath() ) );
    AppendU32( m_values, Path( value.GetPrimPath() ) );
    if ( !isPayload || !IsVersionBelow( 8, 0 ) )
    {
        AppendDouble( m_values, value.GetLayerOffsetOffset() );
        AppendDouble( m_values, value.GetLayerOffsetScale() );
    }
    if ( !isPayload )
    {
        const CUsdValue* custom = value.GetCustomData();
        CUsdValue empty;
        empty.SetDictionary();
        return EncodeDictionaryBody( NULL != custom ? *custom : empty );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeListOp( const CUsdValue& value, UInt64& rep )
{GUCEF_TRACE;

    UInt32 type = 0;
    switch ( value.GetItemKind() )
    {
        case CUsdValue::KIND_TOKEN: type = 32; break;
        case CUsdValue::KIND_STRING: type = 33; break;
        case CUsdValue::KIND_PATH: type = 34; break;
        case CUsdValue::KIND_REFERENCE: type = 35; break;
        case CUsdValue::KIND_PAYLOAD:
            if ( IsVersionBelow( 8, 0 ) )
                return Fail( "A payload list operation needs crate version 0.8.0" );
            type = 55;
            break;
        case CUsdValue::KIND_NONE: type = 54; break;
        default:
            // numbers
            break;
    }
    CUsdValue::EScalarType scalar = CUsdValue::SCALAR_INT;
    if ( 0 == type )
    {
        if ( value.GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) > 0 )
            scalar = value.GetListOpItem( CUsdValue::LISTOP_EXPLICIT, 0 ).GetScalarType();
        else
            for ( UInt32 s=0; s<CUsdValue::LISTOP_SECTION_COUNT; ++s )
                if ( value.GetListOpItemCount( (CUsdValue::EListOpSection) s ) > 0 )
                    scalar = value.GetListOpItem( (CUsdValue::EListOpSection) s, 0 ).GetScalarType();
        type = CUsdValue::SCALAR_INT == scalar ? 36 : ( CUsdValue::SCALAR_INT64 == scalar ? 37 : ( CUsdValue::SCALAR_UINT == scalar ? 38 : 39 ) );
    }
    if ( IsVersionBelow( 2, 0 ) && ( value.GetListOpItemCount( CUsdValue::LISTOP_PREPENDED ) > 0 || value.GetListOpItemCount( CUsdValue::LISTOP_APPENDED ) > 0 ) )
        return Fail( "Prepended and appended list operation items need crate version 0.2.0" );

    const UInt64 at = FilePosition();
    // the header bits: 1 explicit list, 2 explicit items, 4 added, 8 deleted, 16 ordered, 32 prepended, 64 appended
    static const UInt8 bits[ CUsdValue::LISTOP_SECTION_COUNT ] = { 2, 4, 32, 64, 8, 16 };
    UInt8 header = value.IsListOpExplicit() ? 1 : 0;
    for ( UInt32 s=0; s<CUsdValue::LISTOP_SECTION_COUNT; ++s )
        if ( value.GetListOpItemCount( (CUsdValue::EListOpSection) s ) > 0 )
            header = (UInt8) ( header | bits[ s ] );
    AppendU8( m_values, header );
    for ( UInt32 s=0; s<CUsdValue::LISTOP_SECTION_COUNT; ++s )
    {
        const UInt32 count = value.GetListOpItemCount( (CUsdValue::EListOpSection) s );
        if ( 0 == count )
            continue;
        AppendU64( m_values, count );
        for ( UInt32 i=0; i<count; ++i )
        {
            const CUsdValue& item = value.GetListOpItem( (CUsdValue::EListOpSection) s, i );
            switch ( type )
            {
                case 32: AppendU32( m_values, Token( item.GetString() ) ); break;
                case 33: AppendU32( m_values, String( item.GetString() ) ); break;
                case 34: AppendU32( m_values, Path( item.GetString() ) ); break;
                case 35: if ( !EncodeReferenceBody( item, false ) ) return false; break;
                case 55: if ( !EncodeReferenceBody( item, true ) ) return false; break;
                case 54: if ( !EncodeNested( item ) ) return false; break;
                case 37: case 39: AppendU64( m_values, (UInt64) item.GetInt( 0 ) ); break;
                default: AppendU32( m_values, (UInt32) item.GetInt( 0 ) ); break;
            }
        }
    }
    rep = MakeRep( type, false, false, false, at );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeList( const CUsdValue& value, UInt64& rep )
{GUCEF_TRACE;

    UInt32 type = 41;
    switch ( value.GetItemKind() )
    {
        case CUsdValue::KIND_PATH: type = 40; break;
        case CUsdValue::KIND_STRING: type = 50; break;
        case CUsdValue::KIND_NUMERIC: type = 48; break;
        case CUsdValue::KIND_LAYER_OFFSET: type = 49; break;
        default: break;
    }
    const UInt64 at = FilePosition();
    AppendU64( m_values, value.GetListItemCount() );
    for ( UInt32 i=0; i<value.GetListItemCount(); ++i )
    {
        const CUsdValue& item = value.GetListItem( i );
        switch ( type )
        {
            case 40: AppendU32( m_values, Path( item.GetString() ) ); break;
            case 50: AppendU32( m_values, String( item.GetString() ) ); break;
            case 48: AppendDouble( m_values, item.GetReal( 0 ) ); break;
            case 49: AppendDouble( m_values, item.GetLayerOffsetOffset() ); AppendDouble( m_values, item.GetLayerOffsetScale() ); break;
            default: AppendU32( m_values, Token( item.GetString() ) ); break;
        }
    }
    rep = MakeRep( type, false, false, false, at );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeTimeSamples( const CUsdValue& value, UInt64& rep )
{GUCEF_TRACE;

    const UInt32 count = value.GetTimeSampleCount();
    // the times: a vector of doubles, an array of doubles from 0.5.0
    UInt64 timesRep = 0;
    if ( IsVersionBelow( 5, 0 ) )
    {
        timesRep = MakeRep( 48, false, false, false, FilePosition() );
        AppendU64( m_values, count );
        for ( UInt32 i=0; i<count; ++i )
            AppendDouble( m_values, value.GetTimeSampleTime( i ) );
    }
    else
    {
        CUsdValue times;
        times.SetNumeric( CUsdValue::SCALAR_DOUBLE, CUsdValue::SHAPE_SCALAR, 1, true );
        for ( UInt32 i=0; i<count; ++i )
            times.AppendReal( value.GetTimeSampleTime( i ) );
        if ( !EncodeNumeric( times, timesRep ) )
            return false;
    }
    GUCEF::vector< UInt64 > reps;
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt64 sampleRep = 0;
        if ( !EncodeValue( value.GetTimeSampleValue( i ), sampleRep ) )
            return false;
        reps.push_back( sampleRep );
    }
    const UInt64 at = FilePosition();
    AppendU64( m_values, 8 );               // the representation of the times follows this offset
    AppendU64( m_values, timesRep );
    AppendU64( m_values, 8 );               // the values follow this offset
    AppendU64( m_values, count );
    for ( size_t i=0; i<reps.size(); ++i )
        AppendU64( m_values, reps[ i ] );
    rep = MakeRep( 46, false, false, false, at );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeSpline( const CUsdValue& value, UInt64& rep )
{GUCEF_TRACE;

    if ( IsVersionBelow( 12, 0 ) )
        return Fail( "A spline needs crate version 0.12.0" );
    const UInt64 at = FilePosition();
    GUCEF::vector< UInt8 > blob;
    value.GetSplineBlob( blob );
    AppendU64( m_values, blob.size() );
    AppendBytes( m_values, blob.empty() ? GUCEF_NULL : &blob[ 0 ], blob.size() );
    AppendU64( m_values, value.GetSplineCustomDataCount() );
    for ( UInt32 i=0; i<value.GetSplineCustomDataCount(); ++i )
    {
        AppendDouble( m_values, value.GetSplineCustomDataTime( i ) );
        if ( !EncodeDictionaryBody( value.GetSplineCustomData( i ) ) )
            return false;
    }
    rep = MakeRep( 59, false, false, false, at );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeArrayEdit( const CUsdValue& value, UInt64& rep )
{GUCEF_TRACE;

    if ( IsVersionBelow( 14, 0 ) )
        return Fail( "An array edit needs crate version 0.14.0" );
    const CUsdValue& values = value.GetArrayEditValues();
    UInt64 valuesRep = 0;
    UInt64 indexesRep = 0;
    if ( !EncodeValue( values, valuesRep ) || !EncodeValue( value.GetArrayEditIndexes(), indexesRep ) )
        return false;
    const UInt64 at = FilePosition();
    AppendU64( m_values, valuesRep );
    AppendU64( m_values, indexesRep );
    AppendU8( m_values, 0 );
    // the type of the edit is that of the values
    UInt64 result = valuesRep;
    result &= ~( (UInt64) 1 << 63 );
    result &= ~( (UInt64) 1 << 62 );
    result &= ~( (UInt64) 1 << 61 );
    result &= ~( (UInt64) 0xFFFFFFFFFFFFULL );
    result |= at | ( (UInt64) 1 << 60 );
    rep = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::EncodeValue( const CUsdValue& value, UInt64& rep )
{GUCEF_TRACE;

    switch ( value.GetKind() )
    {
        case CUsdValue::KIND_BLOCK: rep = MakeRep( 51, true, false, false, 0 ); return true;
        case CUsdValue::KIND_ANIMATION_BLOCK: rep = MakeRep( 60, true, false, false, 0 ); return true;
        case CUsdValue::KIND_NUMERIC: return EncodeNumeric( value, rep );
        case CUsdValue::KIND_TOKEN:
        case CUsdValue::KIND_STRING:
        case CUsdValue::KIND_ASSET_PATH:
        case CUsdValue::KIND_PATH_EXPRESSION: return EncodeStringLike( value, rep );
        case CUsdValue::KIND_SPECIFIER: rep = MakeRep( 42, true, false, false, (UInt64) value.GetEnumeration() ); return true;
        case CUsdValue::KIND_PERMISSION: rep = MakeRep( 43, true, false, false, (UInt64) value.GetEnumeration() ); return true;
        case CUsdValue::KIND_VARIABILITY: rep = MakeRep( 44, true, false, false, (UInt64) value.GetEnumeration() ); return true;
        case CUsdValue::KIND_DICTIONARY:
        {
            if ( 0 == value.GetEntryCount() )
            {
                rep = MakeRep( 31, true, false, false, 0 );
                return true;
            }
            const UInt64 at = FilePosition();
            if ( !EncodeDictionaryBody( value ) )
                return false;
            rep = MakeRep( 31, false, false, false, at );
            return true;
        }
        case CUsdValue::KIND_VARIANT_SELECTIONS:
        {
            const UInt64 at = FilePosition();
            AppendU64( m_values, value.GetEntryCount() );
            for ( UInt32 i=0; i<value.GetEntryCount(); ++i )
            {
                AppendU32( m_values, String( value.GetEntryKey( i ) ) );
                AppendU32( m_values, String( value.GetEntryValue( i ).GetString() ) );
            }
            rep = MakeRep( 45, false, false, false, at );
            return true;
        }
        case CUsdValue::KIND_LIST_OP: return EncodeListOp( value, rep );
        case CUsdValue::KIND_LIST: return EncodeList( value, rep );
        case CUsdValue::KIND_TIME_SAMPLES: return EncodeTimeSamples( value, rep );
        case CUsdValue::KIND_PAYLOAD:
        {
            const UInt64 at = FilePosition();
            if ( !EncodeReferenceBody( value, true ) )
                return false;
            rep = MakeRep( 47, false, false, false, at );
            return true;
        }
        case CUsdValue::KIND_RELOCATES:
        {
            if ( IsVersionBelow( 11, 0 ) )
                return Fail( "Relocates need crate version 0.11.0" );
            const UInt64 at = FilePosition();
            AppendU64( m_values, value.GetRelocateCount() );
            for ( UInt32 i=0; i<value.GetRelocateCount(); ++i )
            {
                AppendU32( m_values, Path( value.GetRelocateSource( i ) ) );
                AppendU32( m_values, Path( value.GetRelocateTarget( i ) ) );
            }
            rep = MakeRep( 58, false, false, false, at );
            return true;
        }
        case CUsdValue::KIND_SPLINE: return EncodeSpline( value, rep );
        case CUsdValue::KIND_ARRAY_EDIT: return EncodeArrayEdit( value, rep );
        default:
            return Fail( "A value of this kind cannot be written to a crate file: " + value.ToDebugString() );
    }
}

/*-------------------------------------------------------------------------*/

/** The depth first walk of the path tree for the compressed form: the path index, the element token and the jump of each node */
static void
WalkCompressedTree( const GUCEF::vector< GUCEF::vector< UInt32 > >& tree, const GUCEF::vector< UInt32 >& elements, UInt32 node, bool hasSibling,
                    GUCEF::vector< UInt32 >& indexes, GUCEF::vector< UInt32 >& tokensOut, GUCEF::vector< UInt32 >& jumpsOut )
{GUCEF_TRACE;

    const size_t mine = indexes.size();
    indexes.push_back( node );
    tokensOut.push_back( elements[ node ] );
    jumpsOut.push_back( 0 );
    const bool hasChild = !tree[ node ].empty();
    for ( size_t c=0; c<tree[ node ].size(); ++c )
        WalkCompressedTree( tree, elements, tree[ node ][ c ], c + 1 < tree[ node ].size(), indexes, tokensOut, jumpsOut );
    const size_t descendants = indexes.size() - mine - 1;
    Int32 jump = -2;
    if ( hasChild && hasSibling ) jump = (Int32) ( descendants + 1 );
    else if ( hasChild ) jump = -1;
    else if ( hasSibling ) jump = 0;
    jumpsOut[ mine ] = (UInt32) jump;
}

/*-------------------------------------------------------------------------*/

/** The depth first walk of the path tree for the uncompressed form: a header per node, the sibling offset when a node has both */
static void
WalkTree( const GUCEF::vector< GUCEF::vector< UInt32 > >& tree, const GUCEF::vector< UInt32 >& elements, UInt32 node, bool hasSibling, bool legacy, TByteVector& out )
{GUCEF_TRACE;

    const bool hasChild = !tree[ node ].empty();
    const bool isProperty = ( (Int32) elements[ node ] ) < 0;
    if ( legacy )
        AppendU32( out, 0 );
    AppendU32( out, node );
    AppendU32( out, isProperty ? (UInt32) ( 0 - (Int32) elements[ node ] ) : elements[ node ] );
    AppendU8( out, (UInt8) ( ( hasChild ? 1 : 0 ) | ( hasSibling ? 2 : 0 ) | ( isProperty ? 4 : 0 ) ) );
    AppendU8( out, 0 ); AppendU8( out, 0 ); AppendU8( out, 0 );
    size_t siblingSlot = 0;
    if ( hasChild && hasSibling )
    {
        siblingSlot = out.size();
        AppendU64( out, 0 );
    }
    for ( size_t c=0; c<tree[ node ].size(); ++c )
        WalkTree( tree, elements, tree[ node ][ c ], c + 1 < tree[ node ].size(), legacy, out );
    if ( hasChild && hasSibling )
        PatchU64( out, siblingSlot, (UInt64) out.size() );
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::WriteSections( const CUsdLayer& layer, TByteVector& out )
{GUCEF_TRACE;

    const bool compressedSections = !IsVersionBelow( 4, 0 );
    const bool isVersion001 = 0 == m_minor && 1 == m_patch;

    // the fields and field sets of every spec
    GUCEF::map< CORE::CString, UInt32 > fieldIndex;
    GUCEF::vector< UInt32 > fieldSets;
    GUCEF::map< CORE::CString, UInt32 > fieldSetIndex;
    GUCEF::vector< UInt32 > specPaths;
    GUCEF::vector< UInt32 > specFieldSets;
    GUCEF::vector< UInt32 > specTypes;
    Path( "/" );
    for ( UInt32 s=0; s<layer.GetSpecCount(); ++s )
    {
        const CUsdSpec& spec = layer.GetSpecAt( s );
        specPaths.push_back( Path( layer.GetSpecPathAt( s ).GetText() ) );
        specTypes.push_back( (UInt32) spec.GetSpecType() );
        GUCEF::vector< UInt32 > members;
        CORE::CString key;
        for ( UInt32 f=0; f<spec.GetFieldCount(); ++f )
        {
            UInt64 rep = 0;
            if ( !EncodeValue( spec.GetFieldValue( f ), rep ) )
                return Fail( "The field " + spec.GetFieldName( f ) + " of " + layer.GetSpecPathAt( s ).GetText() + " cannot be written: " + m_error );
            const UInt32 token = Token( spec.GetFieldName( f ) );
            const CORE::CString fieldKey = CORE::UInt32ToString( token ) + ":" + CORE::UInt64ToString( rep );
            GUCEF::map< CORE::CString, UInt32 >::const_iterator found = fieldIndex.find( fieldKey );
            UInt32 index = 0;
            if ( found == fieldIndex.end() )
            {
                index = (UInt32) m_fieldTokens.size();
                m_fieldTokens.push_back( token );
                m_fieldReps.push_back( rep );
                fieldIndex[ fieldKey ] = index;
            }
            else
                index = found->second;
            members.push_back( index );
            key += CORE::UInt32ToString( index ) + ",";
        }
        GUCEF::map< CORE::CString, UInt32 >::const_iterator foundSet = fieldSetIndex.find( key );
        if ( foundSet == fieldSetIndex.end() )
        {
            fieldSetIndex[ key ] = (UInt32) fieldSets.size();
            specFieldSets.push_back( (UInt32) fieldSets.size() );
            fieldSets.insert( fieldSets.end(), members.begin(), members.end() );
            fieldSets.push_back( NoIndex );
        }
        else
            specFieldSets.push_back( foundSet->second );
    }

    // the path tree, in depth first order; the children of a path in the order the paths were first met
    GUCEF::vector< GUCEF::vector< UInt32 > > children( m_paths.size() );
    GUCEF::vector< UInt32 > elementTokens( m_paths.size(), 0 );
    const UInt32 emptyToken = Token( CORE::CString() );
    for ( size_t p=1; p<m_paths.size(); ++p )
    {
        // the empty path (the target of a relocate to nothing) has a place in the path table but not in the tree
        if ( m_paths[ p ].IsNULLOrEmpty() )
            continue;
        GUCEF::vector< char > kinds;
        CORE::CString::StringVector names;
        SplitPath( m_paths[ p ], kinds, names );
        CORE::CString parent = "/";
        for ( size_t i=0; i+1<names.size(); ++i )
            parent = JoinPath( parent, kinds[ i ], names[ i ] );
        children[ m_pathIndex[ parent ] ].push_back( (UInt32) p );
        elementTokens[ p ] = Token( names.back() );
        if ( 'P' == kinds.back() )
            elementTokens[ p ] = (UInt32) ( 0 - (Int32) elementTokens[ p ] );
    }
    elementTokens[ 0 ] = emptyToken;

    // the tokens as NUL terminated text
    TByteVector tokenText;
    for ( size_t t=0; t<m_tokens.size(); ++t )
    {
        AppendBytes( tokenText, m_tokens[ t ].C_String(), m_tokens[ t ].ByteSize() > 0 ? m_tokens[ t ].ByteSize() - 1 : 0 );
        tokenText.push_back( 0 );
    }

    // the sections
    TByteVector sections[ 6 ];
    {
        TByteVector& s = sections[ 0 ];
        AppendU64( s, m_tokens.size() );
        if ( compressedSections )
        {
            TByteVector packed;
            if ( !FastCompress( tokenText.empty() ? GUCEF_NULL : &tokenText[ 0 ], tokenText.size(), m_chunkSize, m_literalOnly, packed ) )
                return Fail( "The tokens cannot be compressed: the lz4-block codec is not loaded" );
            AppendU64( s, tokenText.size() );
            AppendU64( s, packed.size() );
            AppendBytes( s, &packed[ 0 ], packed.size() );
        }
        else
        {
            AppendU64( s, tokenText.size() );
            AppendBytes( s, tokenText.empty() ? GUCEF_NULL : &tokenText[ 0 ], tokenText.size() );
        }
    }
    {
        TByteVector& s = sections[ 1 ];
        AppendU64( s, m_strings.size() );
        for ( size_t i=0; i<m_strings.size(); ++i )
            AppendU32( s, m_strings[ i ] );
    }
    {
        TByteVector& s = sections[ 2 ];
        AppendU64( s, m_fieldTokens.size() );
        if ( compressedSections )
        {
            if ( !AppendCompressedIntegers32( m_fieldTokens, s ) )
                return false;
            TByteVector reps;
            for ( size_t i=0; i<m_fieldReps.size(); ++i )
                AppendU64( reps, m_fieldReps[ i ] );
            TByteVector packed;
            if ( !FastCompress( reps.empty() ? GUCEF_NULL : &reps[ 0 ], reps.size(), m_chunkSize, m_literalOnly, packed ) )
                return Fail( "The value representations cannot be compressed" );
            AppendU64( s, packed.size() );
            AppendBytes( s, &packed[ 0 ], packed.size() );
        }
        else
            for ( size_t i=0; i<m_fieldTokens.size(); ++i )
            {
                AppendU32( s, 0 );
                AppendU32( s, m_fieldTokens[ i ] );
                AppendU64( s, m_fieldReps[ i ] );
            }
    }
    {
        TByteVector& s = sections[ 3 ];
        AppendU64( s, fieldSets.size() );
        if ( compressedSections )
        {
            if ( !AppendCompressedIntegers32( fieldSets, s ) )
                return false;
        }
        else
            for ( size_t i=0; i<fieldSets.size(); ++i )
                AppendU32( s, fieldSets[ i ] );
    }
    {
        TByteVector& s = sections[ 4 ];
        AppendU64( s, m_paths.size() );
        if ( compressedSections )
        {
            GUCEF::vector< UInt32 > pathIndexes, tokens, jumps;
            WalkCompressedTree( children, elementTokens, 0, false, pathIndexes, tokens, jumps );
            AppendU64( s, pathIndexes.size() );
            if ( !AppendCompressedIntegers32( pathIndexes, s ) || !AppendCompressedIntegers32( tokens, s ) || !AppendCompressedIntegers32( jumps, s ) )
                return false;
        }
        else
        {
            // a header per node: (0.0.1 only: 4 bytes of padding), the path index, the element token, the bits (1 child, 2 sibling, 4 property), 3 bytes of padding
            WalkTree( children, elementTokens, 0, false, isVersion001, s );
        }
    }
    {
        TByteVector& s = sections[ 5 ];
        AppendU64( s, specPaths.size() );
        if ( compressedSections )
        {
            if ( !AppendCompressedIntegers32( specPaths, s ) || !AppendCompressedIntegers32( specFieldSets, s ) || !AppendCompressedIntegers32( specTypes, s ) )
                return false;
        }
        else
            for ( size_t i=0; i<specPaths.size(); ++i )
            {
                if ( isVersion001 )
                    AppendU32( s, 0 );
                AppendU32( s, specPaths[ i ] );
                AppendU32( s, specFieldSets[ i ] );
                AppendU32( s, specTypes[ i ] );
            }
    }

    // the file: the bootstrap (in 'out'), the values, the sections, the table of contents
    static const char* const names[ 6 ] = { "TOKENS", "STRINGS", "FIELDS", "FIELDSETS", "PATHS", "SPECS" };
    UInt64 starts[ 6 ];
    UInt64 sectionStart = out.size() + m_values.size();
    for ( UInt32 i=0; i<6; ++i )
    {
        starts[ i ] = sectionStart;
        sectionStart += sections[ i ].size();
    }
    if ( !compressedSections )
    {
        // the sibling offsets of the path tree were written relative to the section: add the start of the section
        TByteVector& s = sections[ 4 ];
        const size_t headerSize = isVersion001 ? 16 : 12;
        size_t at = 8;
        while ( at + headerSize <= s.size() )
        {
            const UInt8 flags = s[ at + ( isVersion001 ? 12 : 8 ) ];
            at += headerSize;
            if ( ( flags & 1 ) && ( flags & 2 ) )
            {
                UInt64 relative = 0;
                for ( UInt32 b=0; b<8; ++b )
                    relative |= (UInt64) s[ at + b ] << ( 8 * b );
                PatchU64( s, at, relative + starts[ 4 ] );
                at += 8;
            }
        }
    }
    AppendBytes( out, m_values.empty() ? GUCEF_NULL : &m_values[ 0 ], m_values.size() );
    for ( UInt32 i=0; i<6; ++i )
        AppendBytes( out, sections[ i ].empty() ? GUCEF_NULL : &sections[ i ][ 0 ], sections[ i ].size() );
    const UInt64 tocOffset = out.size();
    AppendU64( out, 6 );
    for ( UInt32 i=0; i<6; ++i )
    {
        char name[ 16 ];
        memset( name, 0, sizeof( name ) );
        strcpy( name, names[ i ] );
        AppendBytes( out, name, sizeof( name ) );
        AppendU64( out, starts[ i ] );
        AppendU64( out, sections[ i ].size() );
    }
    PatchU64( out, 16, tocOffset );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestCrateWriter::Write( const CUsdLayer& layer, TByteVector& out, CORE::CString& error )
{GUCEF_TRACE;

    m_error.Clear();
    m_codesUsed = 0;
    m_tokens.clear();
    m_tokenIndex.clear();
    m_strings.clear();
    m_stringIndex.clear();
    m_paths.clear();
    m_pathIndex.clear();
    m_fieldTokens.clear();
    m_fieldReps.clear();
    m_values.clear();
    out.clear();
    if ( 3 == m_minor )
    {
        error = "Crate version 0.3.0 was never used";
        return false;
    }
    // the bootstrap: the identifier, the version with 5 unused bytes, the offset of the table of contents, 64 reserved bytes
    AppendBytes( out, "PXR-USDC", 8 );
    AppendU8( out, 0 );
    AppendU8( out, m_minor );
    AppendU8( out, m_patch );
    for ( UInt32 i=0; i<5; ++i )
        AppendU8( out, 0 );
    AppendU64( out, 0 );
    for ( UInt32 i=0; i<8; ++i )
        AppendU64( out, 0 );

    if ( !WriteSections( layer, out ) )
    {
        error = m_error;
        out.clear();
        return false;
    }
    return true;
}
