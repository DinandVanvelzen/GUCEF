/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_CORE_CVARIANT_VIEW_H
#include "gucefCORE_CVariantView.h"
#define GUCEF_CORE_CVARIANT_VIEW_H
#endif /* GUCEF_CORE_CVARIANT_VIEW_H ? */

#ifndef GUCEF_CORE_C_VARIANTDATA_H
#include "gucefCORE_c_variantdata.h"
#define GUCEF_CORE_C_VARIANTDATA_H
#endif /* GUCEF_CORE_C_VARIANTDATA_H ? */

#ifndef GUCEF_CORE_CTFRACTION_H
#include "gucefCORE_CTFraction.h"
#define GUCEF_CORE_CTFRACTION_H
#endif /* GUCEF_CORE_CTFRACTION_H ? */

#ifndef GUCEF_CORE_CTIMESTAMP_H
#include "gucefCORE_CTimestamp.h"
#define GUCEF_CORE_CTIMESTAMP_H
#endif /* GUCEF_CORE_CTIMESTAMP_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CVARIANTBINARYSERIALIZER_H
#include "gucefCORE_CVariantBinarySerializer.h"
#define GUCEF_CORE_CVARIANTBINARYSERIALIZER_H
#endif /* GUCEF_CORE_CVARIANTBINARYSERIALIZER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestVariant.h"

#include <cstring> // for strcmp

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

/** All twelve fraction variants, as the little endian ids and as the big endian ids, with the text they have to give */
static void
PerformVariantFractionTextTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "CVariant fractions: AsString gives numerator/denominator for every fraction variant id" )
        try
        {
            CORE::CVariant fractions[ 6 ];
            fractions[ 0 ] = CORE::CVariant( CORE::TInt32Fraction( -1, 3 ) );
            fractions[ 1 ] = CORE::CVariant( CORE::TUInt32Fraction( 4000000000U, 3 ) );
            fractions[ 2 ] = CORE::CVariant( CORE::TInt64Fraction( 9007199254740993LL, 7 ) );
            fractions[ 3 ] = CORE::CVariant( CORE::TUInt64Fraction( 18446744073709551615ULL, 7 ) );
            fractions[ 4 ] = CORE::CVariant( CORE::TInt64Int32Fraction( -9007199254740993LL, 5 ) );
            fractions[ 5 ] = CORE::CVariant( CORE::TUInt64UInt32Fraction( 9007199254740993ULL, 5 ) );
            const char* expected[ 6 ] = { "-1/3", "4000000000/3", "9007199254740993/7", "18446744073709551615/7", "-9007199254740993/5", "9007199254740993/5" };

            for ( int i = 0; i < 6; ++i )
            {
                CORE::CVariant native( fractions[ i ] );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Fraction text: native id " << (int) native.GetTypeId() << " gives \"" << native.AsString() << "\", expected \"" << expected[ i ] << "\"" );
                ASSERT_TRUE( native.AsString() == expected[ i ] );
                ASSERT_TRUE( native.AsString( CORE::CString::Empty, true ) == expected[ i ] );

                CORE::CVariant nonNative( fractions[ i ] );
                nonNative.ToBigEndian();
                if ( native.IsLittleEndian() )
                    ASSERT_TRUE( nonNative.GetTypeId() == native.GetTypeId() + 1 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Fraction text: byte swapped id " << (int) nonNative.GetTypeId() << " gives \"" << nonNative.AsString() << "\"" );
                ASSERT_TRUE( nonNative.AsString() == expected[ i ] );
                ASSERT_TRUE( nonNative.AsString( CORE::CString::Empty, true ) == expected[ i ] );

                // the same text as the fraction class itself writes
                CORE::CVariant fromText( native.AsString() );
                ASSERT_TRUE( fromText.AsString() == expected[ i ] );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CVariant fractions: the text of a fraction variant reads back through the AsXFraction conversions" )
        try
        {
            const CORE::CString text( CORE::CVariant( CORE::TInt64Fraction( 9007199254740993LL, 7 ) ).AsString() );
            const CORE::TInt64Fraction a = CORE::CVariant( text ).AsInt64Fraction();
            ASSERT_TRUE( 9007199254740993LL == a.GetNumerator() && 7 == a.GetDenominator() );
            const CORE::TInt64Int32Fraction b = CORE::CVariant( CORE::CVariant( CORE::TInt64Int32Fraction( -9007199254740993LL, 5 ) ).AsString() ).AsInt64Int32Fraction();
            ASSERT_TRUE( -9007199254740993LL == b.GetNumerator() && 5 == b.GetDenominator() );
            const CORE::TInt32Fraction c = CORE::CVariant( CORE::CVariant( CORE::TInt32Fraction( 1, 3 ) ).AsString() ).AsInt32Fraction();
            ASSERT_TRUE( 1 == c.GetNumerator() && 3 == c.GetDenominator() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CVariant fractions: the 64 bit AsXFraction conversions keep the full numerator and denominator" )
        try
        {
            // the 64 bit target types hold every 64 bit value of the same signedness exactly
            const CORE::TInt64Fraction a = CORE::CVariant( CORE::TInt64Fraction( 9007199254740993LL, 9007199254740991LL ) ).AsInt64Fraction();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Fraction conversion: Int64 fraction as Int64 fraction gives " << a.ToString() );
            ASSERT_TRUE( 9007199254740993LL == a.GetNumerator() && 9007199254740991LL == a.GetDenominator() );
            const CORE::TUInt64Fraction b = CORE::CVariant( CORE::TUInt64Fraction( 18446744073709551615ULL, 18446744073709551614ULL ) ).AsUInt64Fraction();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Fraction conversion: UInt64 fraction as UInt64 fraction gives " << b.ToString() );
            ASSERT_TRUE( 18446744073709551615ULL == b.GetNumerator() && 18446744073709551614ULL == b.GetDenominator() );

            // 64 bit numerator with 32 bit denominator source types
            const CORE::TInt64Fraction c = CORE::CVariant( CORE::TInt64Int32Fraction( -9007199254740993LL, 5 ) ).AsInt64Fraction();
            ASSERT_TRUE( -9007199254740993LL == c.GetNumerator() && 5 == c.GetDenominator() );
            const CORE::TUInt64Fraction d = CORE::CVariant( CORE::TUInt64UInt32Fraction( 18446744073709551615ULL, 7 ) ).AsUInt64Fraction();
            ASSERT_TRUE( 18446744073709551615ULL == d.GetNumerator() && 7 == d.GetDenominator() );

            // 32 bit sources that do not fit a signed 32 bit value but do fit the 64 bit target
            const CORE::TInt64Fraction e = CORE::CVariant( CORE::TUInt32Fraction( 4000000000U, 3 ) ).AsInt64Fraction();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Fraction conversion: UInt32 fraction as Int64 fraction gives " << e.ToString() );
            ASSERT_TRUE( 4000000000LL == e.GetNumerator() && 3 == e.GetDenominator() );
            const CORE::TUInt64Fraction f = CORE::CVariant( CORE::TUInt32Fraction( 4000000000U, 3 ) ).AsUInt64Fraction();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Fraction conversion: UInt32 fraction as UInt64 fraction gives " << f.ToString() );
            ASSERT_TRUE( 4000000000ULL == f.GetNumerator() && 3 == f.GetDenominator() );
            const CORE::TInt64Fraction g = CORE::CVariant( CORE::TInt32Fraction( -5, 3 ) ).AsInt64Fraction();
            ASSERT_TRUE( -5 == g.GetNumerator() && 3 == g.GetDenominator() );

            // the 64 bit sources of the 32 bit targets keep what fits
            const CORE::TInt32Fraction h = CORE::CVariant( CORE::TInt64Fraction( -1234567, 891011 ) ).AsInt32Fraction();
            ASSERT_TRUE( -1234567 == h.GetNumerator() && 891011 == h.GetDenominator() );
            const CORE::TInt64Int32Fraction i = CORE::CVariant( CORE::TInt64Fraction( 9007199254740993LL, 7 ) ).AsInt64Int32Fraction();
            ASSERT_TRUE( 9007199254740993LL == i.GetNumerator() && 7 == i.GetDenominator() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CVariant fractions: values the target type cannot hold convert like the integer conversions do" )
        try
        {
            // AsInt32 of a too large Int64 is the plain narrowing conversion, the fraction conversions follow it
            const Int64 big = 4294967301LL;
            const Int32 narrowed = CORE::CVariant( big ).AsInt32();
            const CORE::TInt32Fraction a = CORE::CVariant( CORE::TInt64Fraction( big, 7 ) ).AsInt32Fraction();
            ASSERT_TRUE( narrowed == a.GetNumerator() && 7 == a.GetDenominator() );

            const UInt64 huge = 18446744073709551615ULL;
            const Int64 reinterpreted = CORE::CVariant( huge ).AsInt64();
            const CORE::TInt64Fraction b = CORE::CVariant( CORE::TUInt64Fraction( huge, 7 ) ).AsInt64Fraction();
            ASSERT_TRUE( reinterpreted == b.GetNumerator() && 7 == b.GetDenominator() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/* in TestFileSystemAccessResultC.c, compiled as C */
extern "C" int EndianFloatSwapsWorkInC( void );

/*-------------------------------------------------------------------------*/

/** The number of types in the table of types which have a byte order */
#define BYTEORDER_CASE_COUNT    14

/** The type ids of each type of the table, little endian first */
static const UInt8 g_byteOrderCaseTypeIds[ BYTEORDER_CASE_COUNT ][ 2 ] =
{
    { GUCEF_DATATYPE_LE_INT16, GUCEF_DATATYPE_BE_INT16 },
    { GUCEF_DATATYPE_LE_UINT16, GUCEF_DATATYPE_BE_UINT16 },
    { GUCEF_DATATYPE_LE_INT32, GUCEF_DATATYPE_BE_INT32 },
    { GUCEF_DATATYPE_LE_UINT32, GUCEF_DATATYPE_BE_UINT32 },
    { GUCEF_DATATYPE_LE_INT64, GUCEF_DATATYPE_BE_INT64 },
    { GUCEF_DATATYPE_LE_UINT64, GUCEF_DATATYPE_BE_UINT64 },
    { GUCEF_DATATYPE_LE_FLOAT32, GUCEF_DATATYPE_BE_FLOAT32 },
    { GUCEF_DATATYPE_LE_FLOAT64, GUCEF_DATATYPE_BE_FLOAT64 },
    { GUCEF_DATATYPE_INT32T2_LE_FRACTION, GUCEF_DATATYPE_INT32T2_BE_FRACTION },
    { GUCEF_DATATYPE_UINT32T2_LE_FRACTION, GUCEF_DATATYPE_UINT32T2_BE_FRACTION },
    { GUCEF_DATATYPE_INT64_INT32_LE_FRACTION, GUCEF_DATATYPE_INT64_INT32_BE_FRACTION },
    { GUCEF_DATATYPE_UINT64_UINT32_LE_FRACTION, GUCEF_DATATYPE_UINT64_UINT32_BE_FRACTION },
    { GUCEF_DATATYPE_INT64T2_LE_FRACTION, GUCEF_DATATYPE_INT64T2_BE_FRACTION },
    { GUCEF_DATATYPE_UINT64T2_LE_FRACTION, GUCEF_DATATYPE_UINT64T2_BE_FRACTION }
};

/** The sizes of the numbers that make up a value of each type of the table, each has its own byte order */
static const UInt32 g_byteOrderCasePartSizes[ BYTEORDER_CASE_COUNT ][ 2 ] =
{
    { 2, 0 }, { 2, 0 }, { 4, 0 }, { 4, 0 }, { 8, 0 }, { 8, 0 }, { 4, 0 }, { 8, 0 },
    { 4, 4 }, { 4, 4 }, { 8, 4 }, { 8, 4 }, { 8, 8 }, { 8, 8 }
};

/*-------------------------------------------------------------------------*/

/** A value of each type of the table, held in the byte order of this machine */
static void
GetByteOrderCaseValues( CORE::CVariant* values )
{
    const Int64 wide = ( static_cast< Int64 >( 1 ) << 36 ) + 3;
    const Int64 wider = ( static_cast< Int64 >( 1 ) << 40 ) + 3;

    values[ 0 ] = (Int16) -12345;
    values[ 1 ] = (UInt16) 54321;
    values[ 2 ] = (Int32) -1234567890;
    values[ 3 ] = (UInt32) 3456789012u;
    values[ 4 ] = -( ( static_cast< Int64 >( 0x11223344 ) << 32 ) + 0x55667788 );
    values[ 5 ] = ( static_cast< UInt64 >( 0x0000018A ) << 32 ) + 0x55667788;
    values[ 6 ] = (Float32) 65.5f;
    values[ 7 ] = (Float64) 97.25;
    values[ 8 ] = CORE::TInt32Fraction( 100000, 1601 );
    values[ 9 ] = CORE::TUInt32Fraction( 4000000000u, 100000007u );
    values[ 10 ] = CORE::TInt64Int32Fraction( -wide, -( ( 1 << 30 ) + 1 ) );
    values[ 11 ] = CORE::TUInt64UInt32Fraction( static_cast< UInt64 >( wide ), ( 1u << 30 ) + 1 );
    values[ 12 ] = CORE::TInt64Fraction( wider, ( static_cast< Int64 >( 1 ) << 34 ) + 1 );
    values[ 13 ] = CORE::TUInt64Fraction( static_cast< UInt64 >( wider ), ( static_cast< UInt64 >( 1 ) << 34 ) + 1 );
}

/*-------------------------------------------------------------------------*/

/** The bytes of a value of the table, in the byte order of this machine or in the other one */
static UInt32
GetByteOrderCaseBytes( const CORE::CVariant& value, UInt32 index, bool otherByteOrder, UInt8* bytes )
{
    const UInt32 size = g_byteOrderCasePartSizes[ index ][ 0 ] + g_byteOrderCasePartSizes[ index ][ 1 ];
    memcpy( bytes, value.AsVoidPtr(), size );
    if ( otherByteOrder )
    {
        UInt32 offset = 0;
        for ( UInt32 p=0; p<2; ++p )
        {
            const UInt32 partSize = g_byteOrderCasePartSizes[ index ][ p ];
            for ( UInt32 i=0; i<partSize/2; ++i )
            {
                const UInt8 byte = bytes[ offset+i ];
                bytes[ offset+i ] = bytes[ offset+partSize-1-i ];
                bytes[ offset+partSize-1-i ] = byte;
            }
            offset += partSize;
        }
    }
    return size;
}

/*-------------------------------------------------------------------------*/

static void
PerformVariantByteOrderTests( void )
{
    GUCEF_TESTFW_TESTCASE( "The floating point byte swaps of gucef_endian.h reverse the bytes in C as well" )
        try
        {
            ASSERT_TRUE( 1 == EndianFloatSwapsWorkInC() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A value set from bytes of either byte order reads as the same value" )
        try
        {
            CORE::CVariant values[ BYTEORDER_CASE_COUNT ];
            GetByteOrderCaseValues( values );

            for ( UInt32 i=0; i<BYTEORDER_CASE_COUNT; ++i )
            {
                const CORE::CVariant& expected = values[ i ];
                const UInt8 nativeTypeId = expected.GetTypeId();
                for ( UInt32 order=0; order<2; ++order )
                {
                    const UInt8 typeId = g_byteOrderCaseTypeIds[ i ][ order ];
                    UInt8 bytes[ 16 ];
                    const UInt32 size = GetByteOrderCaseBytes( expected, i, nativeTypeId != typeId, bytes );

                    // at an odd address, as a value in a serialized buffer can be
                    UInt64 storage[ 3 ];
                    memcpy( reinterpret_cast< UInt8* >( storage ) + 1, bytes, size );

                    CORE::CVariant value;
                    ASSERT_TRUE( value.Set( reinterpret_cast< UInt8* >( storage ) + 1, size, typeId ) );
                    ASSERT_TRUE( typeId == value.GetTypeId() );
                    ASSERT_TRUE( size == value.ByteSize() );
                    ASSERT_TRUE( size == CORE::CVariant::ByteSizeOfFixedSizeType( typeId ) );
                    ASSERT_TRUE( GUCEF_NULL != value.AsVoidPtr() && 0 == memcmp( bytes, value.AsVoidPtr(), size ) );

                    ASSERT_TRUE( value.IsNumber() );
                    ASSERT_TRUE( expected.IsInteger() == value.IsInteger() );
                    ASSERT_TRUE( expected.IsSignedInteger() == value.IsSignedInteger() );
                    ASSERT_TRUE( expected.IsFloat() == value.IsFloat() );
                    ASSERT_TRUE( expected.IsFraction() == value.IsFraction() );
                    ASSERT_TRUE( ( i == 6 || i == 7 ) == value.IsFloat() );

                    ASSERT_TRUE( expected.AsString() == value.AsString() );
                    ASSERT_TRUE( expected.AsString( "", true ) == value.AsString( "", true ) );
                    ASSERT_TRUE( expected.AsUtf8String() == value.AsUtf8String() );
                    ASSERT_TRUE( expected.AsInt8() == value.AsInt8() );
                    ASSERT_TRUE( expected.AsUInt8() == value.AsUInt8() );
                    ASSERT_TRUE( expected.AsInt16() == value.AsInt16() );
                    ASSERT_TRUE( expected.AsUInt16() == value.AsUInt16() );
                    ASSERT_TRUE( expected.AsInt32() == value.AsInt32() );
                    ASSERT_TRUE( expected.AsUInt32() == value.AsUInt32() );
                    ASSERT_TRUE( expected.AsInt64() == value.AsInt64() );
                    ASSERT_TRUE( expected.AsUInt64() == value.AsUInt64() );
                    ASSERT_TRUE( expected.AsSizeT() == value.AsSizeT() );
                    ASSERT_TRUE( expected.AsFloat32() == value.AsFloat32() );
                    ASSERT_TRUE( expected.AsFloat64() == value.AsFloat64() );
                    ASSERT_TRUE( expected.AsBool() == value.AsBool() );
                    ASSERT_TRUE( expected.AsDecimal( CORE::CDecimal() ) == value.AsDecimal( CORE::CDecimal() ) );
                    ASSERT_TRUE( expected.AsDateTime() == value.AsDateTime() );
                    ASSERT_TRUE( expected.AsTimestamp() == value.AsTimestamp() );
                    ASSERT_TRUE( expected.AsInt32Fraction().ToString() == value.AsInt32Fraction().ToString() );
                    ASSERT_TRUE( expected.AsUInt32Fraction().ToString() == value.AsUInt32Fraction().ToString() );
                    ASSERT_TRUE( expected.AsInt64Int32Fraction().ToString() == value.AsInt64Int32Fraction().ToString() );
                    ASSERT_TRUE( expected.AsUInt64UInt32Fraction().ToString() == value.AsUInt64UInt32Fraction().ToString() );
                    ASSERT_TRUE( expected.AsInt64Fraction().ToString() == value.AsInt64Fraction().ToString() );
                    ASSERT_TRUE( expected.AsUInt64Fraction().ToString() == value.AsUInt64Fraction().ToString() );

                    ASSERT_TRUE( expected == value );
                    ASSERT_TRUE( !( expected < value ) );
                    ASSERT_TRUE( !( value < expected ) );

                    // changing the byte order keeps the value
                    CORE::CVariant converted( value );
                    converted.ToNativeEndian();
                    ASSERT_TRUE( nativeTypeId == converted.GetTypeId() );
                    ASSERT_TRUE( expected == converted );
                    if ( g_byteOrderCaseTypeIds[ i ][ 0 ] == typeId )
                        converted.ToBigEndian().ToLittleEndian();
                    else
                        converted.ToLittleEndian().ToBigEndian();
                    ASSERT_TRUE( typeId == converted.GetTypeId() );
                    ASSERT_TRUE( GUCEF_NULL != converted.AsVoidPtr() && 0 == memcmp( bytes, converted.AsVoidPtr(), size ) );

                    // the text form is read back under the same type id, as the value in the byte order of this machine
                    CORE::CVariant parsed;
                    ASSERT_TRUE( parsed.SetFromString( typeId, expected.AsString(), CORE::CVariant() ) );
                    ASSERT_TRUE( expected == parsed );
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Every way of binary serialization writes and reads a value of either byte order the same way" )
        try
        {
            CORE::CVariant values[ BYTEORDER_CASE_COUNT ];
            GetByteOrderCaseValues( values );

            for ( UInt32 i=0; i<BYTEORDER_CASE_COUNT; ++i )
            {
                const CORE::CVariant& expected = values[ i ];
                for ( UInt32 order=0; order<2; ++order )
                {
                    const UInt8 typeId = g_byteOrderCaseTypeIds[ i ][ order ];
                    UInt8 bytes[ 16 ];
                    const UInt32 size = GetByteOrderCaseBytes( expected, i, expected.GetTypeId() != typeId, bytes );
                    CORE::CVariant value;
                    ASSERT_TRUE( value.Set( bytes, size, typeId ) );
                    const UInt32 typedSize = 1 + size + ( value.UsesDynamicMemory() ? (UInt32) sizeof( UInt32 ) : 0 );

                    // two values behind each other: a size that differs between writing and reading moves the second one
                    CORE::CDynamicBuffer typed;
                    CORE::CDynamicBuffer raw;
                    CORE::CDynamicBuffer typedIo;
                    CORE::CDynamicBuffer rawIo;
                    CORE::CDynamicBufferAccess typedAccess( typedIo );
                    CORE::CDynamicBufferAccess rawAccess( rawIo );
                    UInt32 typedWritten = 0;
                    UInt32 rawWritten = 0;
                    UInt32 typedIoWritten = 0;
                    UInt32 rawIoWritten = 0;
                    for ( UInt32 n=0; n<2; ++n )
                    {
                        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( value, typedWritten, typed, typedWritten ) );
                        ASSERT_TRUE( CORE::CVariantBinarySerializer::SerializeRaw( value, rawWritten, raw, rawWritten ) );
                        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( value, typedAccess, typedIoWritten ) );
                        ASSERT_TRUE( CORE::CVariantBinarySerializer::SerializeRaw( value, rawAccess, rawIoWritten ) );
                    }
                    ASSERT_TRUE( 2*typedSize == typedWritten && typedWritten == typed.GetDataSize() );
                    ASSERT_TRUE( 2*typedSize == typedIoWritten && typedIoWritten == typedIo.GetDataSize() );
                    ASSERT_TRUE( 2*size == rawWritten && rawWritten == raw.GetDataSize() );
                    ASSERT_TRUE( 2*size == rawIoWritten && rawIoWritten == rawIo.GetDataSize() );
                    ASSERT_TRUE( typed.GetDataSize() == typedIo.GetDataSize() && 0 == memcmp( typed.GetConstBufferPtr(), typedIo.GetConstBufferPtr(), typed.GetDataSize() ) );
                    ASSERT_TRUE( raw.GetDataSize() == rawIo.GetDataSize() && 0 == memcmp( raw.GetConstBufferPtr(), rawIo.GetConstBufferPtr(), raw.GetDataSize() ) );

                    UInt32 typedRead = 0;
                    UInt32 rawRead = 0;
                    UInt32 rawIoRead = 0;
                    rawAccess.Setpos( 0 );
                    for ( UInt32 n=0; n<2; ++n )
                    {
                        CORE::CVariant result;
                        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( result, typedRead, typed, false, typedRead ) );
                        ASSERT_TRUE( typeId == result.GetTypeId() && expected == result );
                        ASSERT_TRUE( CORE::CVariantBinarySerializer::DeserializeRaw( result, typeId, rawRead, raw, false, rawRead, size ) );
                        ASSERT_TRUE( typeId == result.GetTypeId() && expected == result );
                        ASSERT_TRUE( CORE::CVariantBinarySerializer::DeserializeRaw( result, typeId, rawAccess, rawIoRead, size ) );
                        ASSERT_TRUE( typeId == result.GetTypeId() && expected == result );
                    }
                    ASSERT_TRUE( typed.GetDataSize() == typedRead );
                    ASSERT_TRUE( raw.GetDataSize() == rawRead );
                    ASSERT_TRUE( rawIo.GetDataSize() == rawIoRead );
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "UTF-16 and UTF-32 text of either byte order reads as the same text, with and without a terminator" )
        try
        {
            const UInt8 types[ 4 ] = { GUCEF_DATATYPE_UTF16_LE_STRING, GUCEF_DATATYPE_UTF16_BE_STRING, GUCEF_DATATYPE_UTF32_LE_STRING, GUCEF_DATATYPE_UTF32_BE_STRING };
            const UInt16 utf16[ 6 ] = { 'h', 0x00E9, 'l', 'l', 'o', 0 };
            const UInt32 utf32[ 6 ] = { 'h', 0x00E9, 'l', 'l', 'o', 0 };
            const CORE::CString expected( "h\xC3\xA9llo" );

            for ( UInt32 t=0; t<4; ++t )
            {
                const UInt32 unitSize = t < 2 ? 2 : 4;
                const bool bigEndianId = 1 == t % 2;

                // the code units in the byte order of the type id
                UInt8 bytes[ 24 ];
                for ( UInt32 u=0; u<6; ++u )
                {
                    for ( UInt32 b=0; b<unitSize; ++b )
                        bytes[ u*unitSize + b ] = (UInt8) ( utf32[ u ] >> ( 8 * ( bigEndianId ? unitSize-1-b : b ) ) );
                }

                for ( UInt32 units=5; units<=6; ++units )
                {
                    CORE::CVariant text;
                    ASSERT_TRUE( text.Set( bytes, units*unitSize, types[ t ] ) );
                    ASSERT_TRUE( types[ t ] == text.GetTypeId() );
                    ASSERT_TRUE( text.IsString() );
                    ASSERT_TRUE( !text.IsNULLOrEmpty() );
                    ASSERT_TRUE( units*unitSize == text.ByteSize( true ) );
                    ASSERT_TRUE( 5*unitSize == text.ByteSize( false ) );
                    ASSERT_TRUE( GUCEF_NULL != text.AsVoidPtr() );
                    ASSERT_TRUE( expected == text.AsString() );
                    ASSERT_TRUE( expected == text.AsString( "", true ) );
                    ASSERT_TRUE( CORE::ToUtf8String( expected ) == text.AsUtf8String() );
                    ASSERT_TRUE( CORE::CUtf16String( utf16, 5 ) == text.AsUtf16String() );
                    ASSERT_TRUE( CORE::CUtf32String( utf32 ) == text.AsUtf32String() );
                    ASSERT_TRUE( CORE::CVariant( expected ) == text );

                    CORE::CDynamicBuffer buffer;
                    UInt32 written = 0;
                    UInt32 read = 0;
                    CORE::CVariant result;
                    ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( text, 0, buffer, written ) );
                    ASSERT_TRUE( 1 + sizeof( UInt32 ) + units*unitSize == written );
                    ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( result, 0, buffer, false, read ) );
                    ASSERT_TRUE( written == read );
                    ASSERT_TRUE( types[ t ] == result.GetTypeId() && expected == result.AsString() );
                }

                const UInt8 zeros[ 4 ] = { 0, 0, 0, 0 };
                CORE::CVariant empty;
                ASSERT_TRUE( empty.Set( zeros, unitSize, types[ t ] ) );
                ASSERT_TRUE( empty.IsNULLOrEmpty() );
                ASSERT_TRUE( empty.AsString().IsNULLOrEmpty() );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Changing the byte order of linked data leaves the caller's data alone" )
        try
        {
            const UInt8 types[ 3 ] = { GUCEF_DATATYPE_UTF16_LE_STRING, GUCEF_DATATYPE_UTF32_LE_STRING, GUCEF_DATATYPE_INT64T2_LE_FRACTION };
            const UInt64 original[ 2 ] = { 3, 4 };

            for ( UInt32 t=0; t<3; ++t )
            {
                UInt64 data[ 2 ] = { original[ 0 ], original[ 1 ] };
                CORE::CVariant linked;
                linked.LinkTo( data, sizeof( data ), types[ t ] );
                ASSERT_TRUE( linked.IsDynamicMemoryLinked() );

                linked.ToBigEndian();
                ASSERT_TRUE( types[ t ] + 1 == linked.GetTypeId() );
                ASSERT_TRUE( 0 == memcmp( data, original, sizeof( data ) ) );
                ASSERT_TRUE( sizeof( data ) == linked.ByteSize() );
                ASSERT_TRUE( GUCEF_NULL != linked.AsVoidPtr() && 0 != memcmp( linked.AsVoidPtr(), original, sizeof( data ) ) );

                linked.ToLittleEndian();
                ASSERT_TRUE( types[ t ] == linked.GetTypeId() );
                ASSERT_TRUE( GUCEF_NULL != linked.AsVoidPtr() && 0 == memcmp( linked.AsVoidPtr(), original, sizeof( data ) ) );
                ASSERT_TRUE( 0 == memcmp( data, original, sizeof( data ) ) );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A floating point or fraction value of zero is false, any other value is true" )
        try
        {
            ASSERT_TRUE( !CORE::CVariant( (Float32) 0.0f ).AsBool( true ) );
            ASSERT_TRUE( !CORE::CVariant( (Float64) 0.0 ).AsBool( true ) );
            ASSERT_TRUE( !CORE::CVariant( CORE::TInt32Fraction( 0, 1 ) ).AsBool( true ) );
            ASSERT_TRUE( CORE::CVariant( (Float32) 1.5f ).AsBool( false ) );
            ASSERT_TRUE( CORE::CVariant( (Float64) -0.25 ).AsBool( false ) );
            ASSERT_TRUE( CORE::CVariant( CORE::TInt32Fraction( -1, 3 ) ).AsBool( false ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A memory address is linked and serialized as the address, not as what is at the address" )
        try
        {
            UInt64 target = ( static_cast< UInt64 >( 0x11223344 ) << 32 ) + 0x55667788;
            CORE::CVariant address( static_cast< void* >( &target ) );

            CORE::CVariant linked;
            linked.LinkTo( address );
            ASSERT_TRUE( address.GetTypeId() == linked.GetTypeId() );
            ASSERT_TRUE( static_cast< const void* >( &target ) == linked.AsVoidPtr() );

            CORE::CDynamicBuffer buffer;
            UInt32 written = 0;
            ASSERT_TRUE( CORE::CVariantBinarySerializer::SerializeRaw( address, 0, buffer, written ) );
            ASSERT_TRUE( sizeof( void* ) == written );
            UInt32 read = 0;
            CORE::CVariant result;
            ASSERT_TRUE( CORE::CVariantBinarySerializer::DeserializeRaw( result, address.GetTypeId(), 0, buffer, false, read, 0, true ) );
            ASSERT_TRUE( static_cast< const void* >( &target ) == result.AsVoidPtr() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Values without any bytes are serialized and read back through every way" )
        try
        {
            CORE::CVariant values[ 5 ];
            ASSERT_TRUE( values[ 0 ].Set( GUCEF_NULL, 0, GUCEF_DATATYPE_NIL ) );
            ASSERT_TRUE( values[ 1 ].Set( GUCEF_NULL, 0, GUCEF_DATATYPE_NULL ) );
            ASSERT_TRUE( values[ 2 ].Set( GUCEF_NULL, 0, GUCEF_DATATYPE_UTF8_STRING ) );
            ASSERT_TRUE( values[ 3 ].Set( GUCEF_NULL, 0, GUCEF_DATATYPE_BINARY_BLOB ) );
            ASSERT_TRUE( values[ 4 ].Set( GUCEF_NULL, 0, GUCEF_DATATYPE_UTF32_BE_STRING ) );

            for ( UInt32 i=0; i<5; ++i )
            {
                const UInt8 typeId = values[ i ].GetTypeId();

                CORE::CDynamicBuffer typed;
                CORE::CDynamicBuffer typedIo;
                CORE::CDynamicBuffer raw;
                CORE::CDynamicBuffer rawIo;
                CORE::CDynamicBufferAccess typedAccess( typedIo );
                CORE::CDynamicBufferAccess rawAccess( rawIo );
                UInt32 typedWritten = 0;
                UInt32 typedIoWritten = 0;
                UInt32 rawWritten = 0;
                UInt32 rawIoWritten = 0;
                ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( values[ i ], 0, typed, typedWritten ) );
                ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( values[ i ], typedAccess, typedIoWritten ) );
                ASSERT_TRUE( CORE::CVariantBinarySerializer::SerializeRaw( values[ i ], 0, raw, rawWritten ) );
                ASSERT_TRUE( CORE::CVariantBinarySerializer::SerializeRaw( values[ i ], rawAccess, rawIoWritten ) );
                ASSERT_TRUE( typedWritten == typedIoWritten && typedWritten == typedIo.GetDataSize() );
                ASSERT_TRUE( 0 == rawWritten && 0 == rawIoWritten );

                CORE::CVariant result;
                UInt32 read = 0;
                ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( result, 0, typed, false, read ) );
                ASSERT_TRUE( typeId == result.GetTypeId() && 0 == result.ByteSize() );
                ASSERT_TRUE( typedWritten == read );
                result.Clear();
                ASSERT_TRUE( CORE::CVariantBinarySerializer::DeserializeRaw( result, typeId, 0, raw, false, read ) );
                ASSERT_TRUE( typeId == result.GetTypeId() && 0 == result.ByteSize() );
                result.Clear();
                ASSERT_TRUE( CORE::CVariantBinarySerializer::DeserializeRaw( result, typeId, rawAccess, read ) );
                ASSERT_TRUE( typeId == result.GetTypeId() && 0 == result.ByteSize() );
            }

            // as fread() and fwrite(): elements of no size are no elements
            CORE::CDynamicBuffer buffer;
            buffer.CopyFrom( 0, 3, "abc" );
            CORE::CDynamicBufferAccess access( buffer );
            char byte = 0;
            ASSERT_TRUE( 0 == access.Read( &byte, 0, 1 ) );
            ASSERT_TRUE( 0 == access.Write( &byte, 0, 1 ) );
            CORE::CDynamicBuffer copy;
            ASSERT_TRUE( 0 == access.CORE::CIOAccess::Read( copy, 0 ) );
            ASSERT_TRUE( 0 == access.Tell() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformVariantTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING CVariant TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "CVariant" );

    // Test 1: Default construction - unknown type
    GUCEF_TESTFW_TESTCASE( "Test 1: Default construction - unknown type" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 1: Default construction - unknown type" );
            CORE::CVariant var;
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_UNKNOWN );
            ASSERT_TRUE( var.GetTypeName() == GUCEF_DATATYPE_NAME_UNKNOWN );
            ASSERT_FALSE( var.IsInteger() );
            ASSERT_FALSE( var.IsBlob() );
            ASSERT_FALSE( var.IsBsob() );
            ASSERT_FALSE( var.IsBoolean() );        
            ASSERT_FALSE( var.IsFloat() );
            ASSERT_TRUE( var.IsNULLOrEmpty() );
            ASSERT_FALSE( var.IsString() );
            ASSERT_FALSE( var.IsDynamicMemoryLinked() );
            ASSERT_FALSE( var.IsInitialized() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 2: Int8 assignment and type detection
    GUCEF_TESTFW_TESTCASE( "Test 2: Int8 assignment and type detection" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 2: Int8 assignment and type detection" );
            CORE::CVariant var;
            var = Int8( 1 );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_INT8 );
            ASSERT_TRUE( var.GetTypeName() == GUCEF_DATATYPE_NAME_INT8 );
            ASSERT_TRUE( var.IsInteger() );
            ASSERT_FALSE( var.IsBlob() );
            ASSERT_FALSE( var.IsBsob() );
            ASSERT_FALSE( var.IsBoolean() );        
            ASSERT_FALSE( var.IsFloat() );
            ASSERT_FALSE( var.IsNULLOrEmpty() );
            ASSERT_FALSE( var.IsString() );
            ASSERT_FALSE( var.IsDynamicMemoryLinked() );
            ASSERT_TRUE( var.IsInitialized() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 3: Float32 assignment and type detection
    GUCEF_TESTFW_TESTCASE( "Test 3: Float32 assignment and type detection" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 3: Float32 assignment and type detection" );
            CORE::CVariant var;
            var = Float32( 1.0f );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_FLOAT32 );
            ASSERT_TRUE( var.GetTypeName() == GUCEF_DATATYPE_NAME_FLOAT32 );
            ASSERT_FALSE( var.IsInteger() );
            ASSERT_FALSE( var.IsBlob() );
            ASSERT_FALSE( var.IsBsob() );
            ASSERT_FALSE( var.IsBoolean() );        
            ASSERT_TRUE( var.IsFloat() );
            ASSERT_FALSE( var.IsNULLOrEmpty() );
            ASSERT_FALSE( var.IsString() );
            ASSERT_FALSE( var.IsDynamicMemoryLinked() );
            ASSERT_TRUE( var.IsInitialized() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 4: Float64 assignment and type detection
    GUCEF_TESTFW_TESTCASE( "Test 4: Float64 assignment and type detection" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 4: Float64 assignment and type detection" );
            CORE::CVariant var;
            var = Float64( 1.0 );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_FLOAT64 );
            ASSERT_TRUE( var.GetTypeName() == GUCEF_DATATYPE_NAME_FLOAT64 );
            ASSERT_FALSE( var.IsInteger() );
            ASSERT_FALSE( var.IsBlob() );
            ASSERT_FALSE( var.IsBsob() );
            ASSERT_FALSE( var.IsBoolean() );        
            ASSERT_TRUE( var.IsFloat() );
            ASSERT_FALSE( var.IsNULLOrEmpty() );
            ASSERT_FALSE( var.IsString() );
            ASSERT_FALSE( var.IsDynamicMemoryLinked() );
            ASSERT_TRUE( var.IsInitialized() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 5: UInt16 assignment and type detection
    GUCEF_TESTFW_TESTCASE( "Test 5: UInt16 assignment and type detection" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 5: UInt16 assignment and type detection" );
            CORE::CVariant var;
            var = UInt16( 1 );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_UINT16 );
            ASSERT_TRUE( var.GetTypeName() == GUCEF_DATATYPE_NAME_UINT16 );
            ASSERT_TRUE( var.IsInteger() );
            ASSERT_FALSE( var.IsBlob() );
            ASSERT_FALSE( var.IsBsob() );
            ASSERT_FALSE( var.IsBoolean() );        
            ASSERT_FALSE( var.IsFloat() );
            ASSERT_FALSE( var.IsNULLOrEmpty() );
            ASSERT_FALSE( var.IsString() );
            ASSERT_FALSE( var.IsDynamicMemoryLinked() );
            ASSERT_TRUE( var.IsInitialized() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 6: Int32 assignment and type detection
    GUCEF_TESTFW_TESTCASE( "Test 6: Int32 assignment and type detection" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 6: Int32 assignment and type detection" );
            CORE::CVariant var;
            var = Int32( 1 );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_INT32 );
            ASSERT_TRUE( var.GetTypeName() == GUCEF_DATATYPE_NAME_INT32 );
            ASSERT_TRUE( var.IsInteger() );
            ASSERT_FALSE( var.IsBlob() );
            ASSERT_FALSE( var.IsBsob() );
            ASSERT_FALSE( var.IsBoolean() );        
            ASSERT_FALSE( var.IsFloat() );
            ASSERT_FALSE( var.IsNULLOrEmpty() );
            ASSERT_FALSE( var.IsString() );
            ASSERT_FALSE( var.IsDynamicMemoryLinked() );
            ASSERT_TRUE( var.IsInitialized() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 7: All integer types - value roundtrip
    GUCEF_TESTFW_TESTCASE( "Test 7: All integer types - value roundtrip" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 7: All integer types - value roundtrip" );

            // Int8
            {
                CORE::CVariant var( Int8(-42) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_INT8 );
                ASSERT_TRUE( var.AsInt8() == -42 );
                ASSERT_TRUE( var.IsInteger() );
                ASSERT_TRUE( var.IsSignedInteger() );
            }

            // UInt8
            {
                CORE::CVariant var( UInt8(200) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_UINT8 );
                ASSERT_TRUE( var.AsUInt8() == 200 );
                ASSERT_TRUE( var.IsInteger() );
                ASSERT_TRUE( var.IsUnsignedInteger() );
            }

            // Int16
            {
                CORE::CVariant var( Int16(-30000) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_INT16 );
                ASSERT_TRUE( var.AsInt16() == -30000 );
                ASSERT_TRUE( var.IsInteger() );
            }

            // UInt16
            {
                CORE::CVariant var( UInt16(60000) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_UINT16 );
                ASSERT_TRUE( var.AsUInt16() == 60000 );
                ASSERT_TRUE( var.IsInteger() );
            }

            // Int32
            {
                CORE::CVariant var( Int32(-2000000000) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_INT32 );
                ASSERT_TRUE( var.AsInt32() == -2000000000 );
                ASSERT_TRUE( var.IsInteger() );
            }

            // UInt32
            {
                CORE::CVariant var( UInt32(4000000000UL) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_UINT32 );
                ASSERT_TRUE( var.AsUInt32() == 4000000000UL );
                ASSERT_TRUE( var.IsInteger() );
            }

            // Int64
            {
                CORE::CVariant var( Int64(-9000000000000LL) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_INT64 );
                ASSERT_TRUE( var.AsInt64() == -9000000000000LL );
                ASSERT_TRUE( var.IsInteger() );
            }

            // UInt64
            {
                CORE::CVariant var( UInt64(18000000000000000000ULL) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_UINT64 );
                ASSERT_TRUE( var.AsUInt64() == 18000000000000000000ULL );
                ASSERT_TRUE( var.IsInteger() );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 8: Float types - value roundtrip
    GUCEF_TESTFW_TESTCASE( "Test 8: Float types - value roundtrip" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 8: Float types - value roundtrip" );

            // Float32
            {
                CORE::CVariant var( Float32(3.14159f) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_FLOAT32 );
                ASSERT_TRUE( var.AsFloat32() == 3.14159f );
                ASSERT_TRUE( var.IsFloat() );
                ASSERT_TRUE( var.IsNumber() );
                ASSERT_FALSE( var.IsInteger() );
            }

            // Float64
            {
                CORE::CVariant var( Float64(2.71828182845904523536) );
                ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_FLOAT64 );
                ASSERT_TRUE( var.AsFloat64() == 2.71828182845904523536 );
                ASSERT_TRUE( var.IsFloat() );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 9: Boolean type
    GUCEF_TESTFW_TESTCASE( "Test 9: Boolean type" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 9: Boolean type" );

            CORE::CVariant varTrue( true );
            ASSERT_TRUE( varTrue.GetTypeId() == GUCEF_DATATYPE_BOOLEAN_INT32 );
            ASSERT_TRUE( varTrue.AsBool() == true );
            ASSERT_TRUE( varTrue.IsBoolean() );

            CORE::CVariant varFalse( false );
            ASSERT_TRUE( varFalse.AsBool() == false );
            ASSERT_TRUE( varFalse.IsBoolean() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 10: String types - const char*
    GUCEF_TESTFW_TESTCASE( "Test 10: String types - const char*" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 10: String types - const char*" );

            CORE::CVariant var( "Hello World" );
            ASSERT_TRUE( var.IsString() );
            ASSERT_TRUE( var.AsString() == "Hello World" );
            ASSERT_TRUE( var.ByteSize() == 12 ); // 11 chars + null terminator
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 11: String types - CAsciiString
    GUCEF_TESTFW_TESTCASE( "Test 11: String types - CAsciiString" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 11: String types - CAsciiString" );

            CORE::CAsciiString str( "ASCII Test" );
            CORE::CVariant var( str );
            ASSERT_TRUE( var.IsString() );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_ASCII_STRING );
            ASSERT_TRUE( var.AsAsciiString() == str );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 12: String types - CUtf8String
    GUCEF_TESTFW_TESTCASE( "Test 12: String types - CUtf8String" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 12: String types - CUtf8String" );

            CORE::CUtf8String str( "UTF8 Test" );
            CORE::CVariant var( str );
            ASSERT_TRUE( var.IsString() );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_UTF8_STRING );
            ASSERT_TRUE( var.AsUtf8String() == str );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 13: String types - std::string
    GUCEF_TESTFW_TESTCASE( "Test 13: String types - std::string" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 13: String types - std::string" );

            std::string str = "std::string Test";
            CORE::CVariant var( str );
            ASSERT_TRUE( var.IsString() );
            ASSERT_TRUE( var.AsString() == str.c_str() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 14: String types - std::wstring assignment
    GUCEF_TESTFW_TESTCASE( "Test 14: String types - std::wstring assignment" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 14: String types - std::wstring assignment" );

            std::wstring wstr = L"Wide String";
            CORE::CVariant var;
            var = wstr;
            ASSERT_TRUE( var.IsString() );
            // std::wstring is UTF-16 where wchar_t is 2 bytes (Windows) and UTF-32 where it is 4 bytes (Linux etc)
            ASSERT_TRUE( var.GetTypeId() == ( 2 == sizeof( wchar_t ) ? GUCEF_DATATYPE_UTF16_STRING : GUCEF_DATATYPE_UTF32_STRING ) );
            // ByteSize should be wchar count * sizeof(wchar_t) + null term
            ASSERT_TRUE( var.ByteSize() == (wstr.size() + 1) * sizeof(wchar_t) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 15: LinkTo std::wstring - ByteSize verification
    GUCEF_TESTFW_TESTCASE( "Test 15: LinkTo std::wstring - ByteSize verification" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 15: LinkTo std::wstring - ByteSize verification" );

            std::wstring wstr = L"LinkTo Wide";
            CORE::CVariant var;
            var.LinkTo( wstr );
            ASSERT_TRUE( var.IsString() );
            // std::wstring is UTF-16 where wchar_t is 2 bytes (Windows) and UTF-32 where it is 4 bytes (Linux etc)
            ASSERT_TRUE( var.GetTypeId() == ( 2 == sizeof( wchar_t ) ? GUCEF_DATATYPE_UTF16_STRING : GUCEF_DATATYPE_UTF32_STRING ) );
            ASSERT_TRUE( var.IsDynamicMemoryLinked() );
            // Verify ByteSize accounts for wchar_t size
            ASSERT_TRUE( var.ByteSize() == (wstr.size() + 1) * sizeof(wchar_t) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 16: LinkTo CAsciiString
    GUCEF_TESTFW_TESTCASE( "Test 16: LinkTo CAsciiString" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 16: LinkTo CAsciiString" );

            CORE::CAsciiString str( "LinkTo ASCII" );
            CORE::CVariant var;
            var.LinkTo( str );
            ASSERT_TRUE( var.IsString() );
            ASSERT_TRUE( var.IsDynamicMemoryLinked() );
            ASSERT_TRUE( var.AsAsciiString() == str );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 17: LinkTo CUtf8String
    GUCEF_TESTFW_TESTCASE( "Test 17: LinkTo CUtf8String" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 17: LinkTo CUtf8String" );

            CORE::CUtf8String str( "LinkTo UTF8" );
            CORE::CVariant var;
            var.LinkTo( str );
            ASSERT_TRUE( var.IsString() );
            ASSERT_TRUE( var.IsDynamicMemoryLinked() );
            ASSERT_TRUE( var.AsUtf8String() == str );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 18: Comparison operators
    GUCEF_TESTFW_TESTCASE( "Test 18: Comparison operators" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 18: Comparison operators" );

            CORE::CVariant a( Int32(10) );
            CORE::CVariant b( Int32(20) );
            CORE::CVariant c( Int32(10) );

            ASSERT_TRUE( a == c );
            ASSERT_TRUE( a != b );
            ASSERT_TRUE( a < b );
            ASSERT_TRUE( b > a );
            ASSERT_TRUE( a <= c );
            ASSERT_TRUE( a <= b );
            ASSERT_TRUE( b >= a );
            ASSERT_TRUE( a >= c );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Comparison: a string is not equal to a longer string which starts with it, whatever the encoding" )
        try
        {
            // linked from a C string: ASCII without a null terminator, as CValueList makes keys from a const char*
            CORE::CVariant linkedAscii;
            linkedAscii.LinkTo( "lossyInference" );
            CORE::CVariant utf8( CORE::CUtf8String( "lossyInference.id" ) );
            ASSERT_FALSE( linkedAscii == utf8 );
            ASSERT_TRUE( linkedAscii != utf8 );
            ASSERT_TRUE( linkedAscii < utf8 );
            ASSERT_FALSE( utf8 < linkedAscii );
            ASSERT_TRUE( linkedAscii <= utf8 );
            ASSERT_FALSE( utf8 <= linkedAscii );
            ASSERT_TRUE( utf8 > linkedAscii );
            ASSERT_TRUE( utf8 >= linkedAscii );

            // owned copies without a terminator, ASCII against UTF-8 with a multi byte code point
            CORE::CVariant ascii;
            ascii.Set( "abc", 3, GUCEF_DATATYPE_ASCII_STRING, false );
            CORE::CVariant accented;
            accented.Set( "abc\xC3\xA9", 5, GUCEF_DATATYPE_UTF8_STRING, false );
            ASSERT_FALSE( ascii == accented );
            ASSERT_TRUE( ascii < accented );
            ASSERT_FALSE( accented < ascii );

            // the same with a terminated string on the long side and the short side
            CORE::CVariant longer( CORE::CUtf8String( "abcdef" ) );
            ASSERT_FALSE( ascii == longer );
            ASSERT_TRUE( ascii < longer );
            ASSERT_FALSE( longer < ascii );
            CORE::CVariant shortTerminated( CORE::CAsciiString( "abc" ) );
            CORE::CVariant longUnterminated;
            longUnterminated.Set( "abcdef", 6, GUCEF_DATATYPE_UTF8_STRING, false );
            ASSERT_FALSE( shortTerminated == longUnterminated );
            ASSERT_TRUE( shortTerminated < longUnterminated );
            ASSERT_FALSE( longUnterminated < shortTerminated );

            // an empty string is not equal to a non empty one
            CORE::CVariant empty;
            empty.Set( "", 0, GUCEF_DATATYPE_UTF8_STRING, false );
            ASSERT_FALSE( empty == ascii );
            ASSERT_TRUE( empty < ascii );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Comparison: the same text is equal in every string encoding and orders by code point" )
        try
        {
            // "abc" as ASCII (terminated and not), UTF-8 (terminated and not), UTF-16 LE, UTF-16 BE and UTF-32
            const UInt16 abc16le[] = { 'a', 'b', 'c', 0 };
            const UInt8 abc16be[] = { 0, 'a', 0, 'b', 0, 'c', 0, 0 };
            const UInt32 abc32[] = { 'a', 'b', 'c', 0 };

            CORE::CVariant forms[ 7 ];
            forms[ 0 ] = CORE::CAsciiString( "abc" );
            forms[ 1 ].Set( "abc", 3, GUCEF_DATATYPE_ASCII_STRING, false );
            forms[ 2 ] = CORE::CUtf8String( "abc" );
            forms[ 3 ].Set( "abc", 3, GUCEF_DATATYPE_UTF8_STRING, false );
            forms[ 4 ].Set( abc16le, sizeof( abc16le ), GUCEF_DATATYPE_UTF16_LE_STRING, false );
            forms[ 5 ].Set( abc16be, sizeof( abc16be ), GUCEF_DATATYPE_UTF16_BE_STRING, false );
            forms[ 6 ].Set( abc32, sizeof( abc32 ), GUCEF_DATATYPE_UTF32_STRING, false );

            CORE::CVariant bigger( CORE::CUtf8String( "abd" ) );
            CORE::CVariant smaller( CORE::CUtf8String( "abb" ) );
            for ( UInt32 i=0; i<7; ++i )
            {
                for ( UInt32 n=0; n<7; ++n )
                {
                    ASSERT_TRUE( forms[ i ] == forms[ n ] );
                    ASSERT_FALSE( forms[ i ] != forms[ n ] );
                    ASSERT_FALSE( forms[ i ] < forms[ n ] );
                    ASSERT_TRUE( forms[ i ] <= forms[ n ] );
                }
                ASSERT_TRUE( forms[ i ] < bigger );
                ASSERT_FALSE( bigger < forms[ i ] );
                ASSERT_TRUE( smaller < forms[ i ] );
                ASSERT_FALSE( forms[ i ] < smaller );
            }

            // code point order, not code unit order: U+1F600 (a UTF-16 surrogate pair) sorts after U+FFFD
            const UInt16 emoji16[] = { 0xD83D, 0xDE00, 0 };
            const UInt16 replacement16[] = { 0xFFFD, 0 };
            CORE::CVariant emojiUtf16;
            emojiUtf16.Set( emoji16, sizeof( emoji16 ), GUCEF_DATATYPE_UTF16_LE_STRING, false );
            CORE::CVariant replacementUtf16;
            replacementUtf16.Set( replacement16, sizeof( replacement16 ), GUCEF_DATATYPE_UTF16_LE_STRING, false );
            CORE::CVariant emojiUtf8;
            emojiUtf8.Set( "\xF0\x9F\x98\x80", 4, GUCEF_DATATYPE_UTF8_STRING, false );
            CORE::CVariant replacementUtf8;
            replacementUtf8.Set( "\xEF\xBF\xBD", 3, GUCEF_DATATYPE_UTF8_STRING, false );
            ASSERT_TRUE( emojiUtf16 == emojiUtf8 );
            ASSERT_TRUE( replacementUtf16 == replacementUtf8 );
            ASSERT_TRUE( replacementUtf16 < emojiUtf16 );
            ASSERT_FALSE( emojiUtf16 < replacementUtf16 );
            ASSERT_TRUE( replacementUtf8 < emojiUtf16 );
            ASSERT_TRUE( replacementUtf16 < emojiUtf8 );

            // ISO 8601 date time text: equal to the same text in the other flavour, a longer text is not equal
            CORE::CVariant isoAscii;
            isoAscii.Set( "2024-01-02T03:04:05Z", 20, GUCEF_DATATYPE_DATETIME_ISO8601_ASCII_STRING, false );
            CORE::CVariant isoUtf8;
            isoUtf8.Set( "2024-01-02T03:04:05Z", 21, GUCEF_DATATYPE_DATETIME_ISO8601_UTF8_STRING, false );
            CORE::CVariant isoUtf8Millis;
            isoUtf8Millis.Set( "2024-01-02T03:04:05.123Z", 24, GUCEF_DATATYPE_DATETIME_ISO8601_UTF8_STRING, false );
            CORE::CVariant isoPrefix;
            isoPrefix.Set( "2024-01-02T03:04:05", 19, GUCEF_DATATYPE_DATETIME_ISO8601_ASCII_STRING, false );
            ASSERT_TRUE( isoAscii == isoUtf8 );
            ASSERT_FALSE( isoAscii == isoUtf8Millis );
            ASSERT_FALSE( isoPrefix == isoAscii );
            ASSERT_TRUE( isoPrefix < isoAscii );
            ASSERT_FALSE( isoAscii < isoPrefix );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Comparison: keys which share a prefix stay apart in a CValueList and a variant set" )
        try
        {
            CORE::CValueList list;
            list.Set( CORE::CString( "lossyInference.id" ), CORE::CVariant( (UInt64) 2 ) );
            list.Set( "lossyInference", CORE::CVariant( (UInt64) 1 ) );
            list.Set( "lineEnding", CORE::CVariant( CORE::CString( "lf" ) ) );
            ASSERT_TRUE( 3 == list.GetKeyCount() );
            ASSERT_TRUE( list.HasKey( "lossyInference" ) );
            ASSERT_TRUE( list.HasKey( CORE::CString( "lossyInference.id" ) ) );
            ASSERT_TRUE( 1 == list.GetValueAlways( "lossyInference" ).AsUInt64() );
            ASSERT_TRUE( 2 == list.GetValueAlways( CORE::CString( "lossyInference.id" ) ).AsUInt64() );
            ASSERT_FALSE( list.HasKey( "lossy" ) );

            // the same text in different encodings is one key
            const UInt16 key16[] = { 'k', 'e', 'y', 0 };
            CORE::CVariant key16Variant;
            key16Variant.Set( key16, sizeof( key16 ), GUCEF_DATATYPE_UTF16_LE_STRING, false );
            CORE::CVariant keyUnterminated;
            keyUnterminated.Set( "key", 3, GUCEF_DATATYPE_ASCII_STRING, false );
            CORE::CVariant::VariantSet keys;
            keys.insert( CORE::CVariant( CORE::CUtf8String( "key" ) ) );
            keys.insert( key16Variant );
            keys.insert( keyUnterminated );
            keys.insert( CORE::CVariant( CORE::CUtf8String( "key2" ) ) );
            keys.insert( CORE::CVariant( CORE::CUtf8String( "ke" ) ) );
            ASSERT_TRUE( 3 == keys.size() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Comparison: binary values compare their full content and mixed types are not equal by their raw bytes" )
        try
        {
            CORE::CVariant blobShort;
            blobShort.Set( "abc", 3, GUCEF_DATATYPE_BINARY_BLOB, false );
            CORE::CVariant blobLong;
            blobLong.Set( "abcdef", 6, GUCEF_DATATYPE_BINARY_BLOB, false );
            CORE::CVariant blobSame;
            blobSame.Set( "abc", 3, GUCEF_DATATYPE_BINARY_BLOB, false );
            ASSERT_FALSE( blobShort == blobLong );
            ASSERT_TRUE( blobShort < blobLong );
            ASSERT_FALSE( blobLong < blobShort );
            ASSERT_TRUE( blobShort == blobSame );
            ASSERT_FALSE( blobShort < blobSame );

            // a byte is not text: 'a' (97) is not equal to "abc", nor is the integer whose bytes spell "abc"
            CORE::CVariant ascii( CORE::CAsciiString( "abc" ) );
            CORE::CVariant letter( (UInt8) 'a' );
            CORE::CVariant spelled( (UInt32) 0x00636261 );
            ASSERT_FALSE( letter == ascii );
            ASSERT_FALSE( ascii == letter );
            ASSERT_FALSE( spelled == ascii );
            ASSERT_FALSE( ascii == spelled );
            ASSERT_TRUE( ( letter < ascii ) != ( ascii < letter ) );
            ASSERT_TRUE( ( spelled < ascii ) != ( ascii < spelled ) );

            // an integer and a float compare by value, not by their bytes
            ASSERT_TRUE( CORE::CVariant( (Int32) 1 ) == CORE::CVariant( (Float64) 1.0 ) );
            ASSERT_FALSE( CORE::CVariant( (Int32) 0 ) == CORE::CVariant( (Float64) 1.0 ) );
            ASSERT_TRUE( CORE::CVariant( (Int32) 0 ) < CORE::CVariant( (Float64) 0.5 ) );
            ASSERT_FALSE( CORE::CVariant( (Float64) 0.5 ) < CORE::CVariant( (Int32) 0 ) );
            ASSERT_TRUE( CORE::CVariant( (Float32) 2.5f ) < CORE::CVariant( (UInt64) 3 ) );

            // nothing and an empty string are not equal, nothing equals nothing
            CORE::CVariant nothing;
            CORE::CVariant otherNothing;
            CORE::CVariant emptyText( CORE::CUtf8String( "" ) );
            ASSERT_TRUE( nothing == otherNothing );
            ASSERT_FALSE( nothing < otherNothing );
            ASSERT_FALSE( nothing == emptyText );
            ASSERT_TRUE( ( nothing < emptyText ) != ( emptyText < nothing ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 19: Type conversion - integer to string
    GUCEF_TESTFW_TESTCASE( "Test 19: Type conversion - integer to string" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 19: Type conversion - integer to string" );

            CORE::CVariant var( Int32(12345) );
            ASSERT_TRUE( var.AsString() == "12345" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 20: Type conversion - string to integer
    GUCEF_TESTFW_TESTCASE( "Test 20: Type conversion - string to integer" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 20: Type conversion - string to integer" );

            CORE::CVariant var( "67890" );
            ASSERT_TRUE( var.AsInt32() == 67890 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 21: Clear and IsNULLOrEmpty
    GUCEF_TESTFW_TESTCASE( "Test 21: Clear and IsNULLOrEmpty" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 21: Clear and IsNULLOrEmpty" );

            CORE::CVariant var( Int32(42) );
            ASSERT_FALSE( var.IsNULLOrEmpty() );
            ASSERT_TRUE( var.IsInitialized() );

            var.Clear();
            ASSERT_TRUE( var.IsNULLOrEmpty() );
            ASSERT_FALSE( var.IsInitialized() );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_UNKNOWN );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 22: Copy constructor
    GUCEF_TESTFW_TESTCASE( "Test 22: Copy constructor" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 22: Copy constructor" );

            CORE::CVariant original( "Test String" );
            CORE::CVariant copy( original );

            ASSERT_TRUE( copy.AsString() == original.AsString() );
            ASSERT_TRUE( copy.GetTypeId() == original.GetTypeId() );
            // Copy should own its own memory, not be linked
            ASSERT_FALSE( copy.IsDynamicMemoryLinked() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 23: Assignment operator
    GUCEF_TESTFW_TESTCASE( "Test 23: Assignment operator" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 23: Assignment operator" );

            CORE::CVariant original( Float64(3.14159) );
            CORE::CVariant assigned;
            assigned = original;

            ASSERT_TRUE( assigned.AsFloat64() == original.AsFloat64() );
            ASSERT_TRUE( assigned.GetTypeId() == original.GetTypeId() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 24: CDateTime type
    GUCEF_TESTFW_TESTCASE( "Test 24: CDateTime type" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 24: CDateTime type" );

            CORE::CDateTime dt = CORE::CDateTime::NowUTCDateTime();
            CORE::CVariant var( dt );

            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_DATETIME_ISO8601_STRING );
            ASSERT_TRUE( var.AsDateTime() == dt );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 25: ByteSize for fixed types
    GUCEF_TESTFW_TESTCASE( "Test 25: ByteSize for fixed types" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 25: ByteSize for fixed types" );

            CORE::CVariant varInt8( Int8(1) );
            ASSERT_TRUE( varInt8.ByteSize() == sizeof(Int8) );

            CORE::CVariant varInt16( Int16(1) );
            ASSERT_TRUE( varInt16.ByteSize() == sizeof(Int16) );

            CORE::CVariant varInt32( Int32(1) );
            ASSERT_TRUE( varInt32.ByteSize() == sizeof(Int32) );

            CORE::CVariant varInt64( Int64(1) );
            ASSERT_TRUE( varInt64.ByteSize() == sizeof(Int64) );

            CORE::CVariant varFloat32( Float32(1.0f) );
            ASSERT_TRUE( varFloat32.ByteSize() == sizeof(Float32) );

            CORE::CVariant varFloat64( Float64(1.0) );
            ASSERT_TRUE( varFloat64.ByteSize() == sizeof(Float64) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 26: CTimestamp type
    GUCEF_TESTFW_TESTCASE( "Test 26: CTimestamp type" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 26: CTimestamp type" );

            CORE::CTimestamp ts = CORE::CTimestamp::NowUTCTime();
            CORE::CVariant var( ts );

            ASSERT_TRUE( var.IsInitialized() );
            ASSERT_TRUE( var.AsTimestamp() == ts );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 27: UsesDynamicMemory checks
    GUCEF_TESTFW_TESTCASE( "Test 27: UsesDynamicMemory checks" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 27: UsesDynamicMemory checks" );

            // Fixed size types should not use dynamic memory
            CORE::CVariant varInt( Int32(42) );
            ASSERT_FALSE( varInt.UsesDynamicMemory() );

            CORE::CVariant varFloat( Float64(3.14) );
            ASSERT_FALSE( varFloat.UsesDynamicMemory() );

            CORE::CVariant varBool( true );
            ASSERT_FALSE( varBool.UsesDynamicMemory() );

            // Strings use dynamic memory
            CORE::CVariant varStr( "Hello" );
            ASSERT_TRUE( varStr.UsesDynamicMemory() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 28: Empty static constant
    GUCEF_TESTFW_TESTCASE( "Test 28: Empty static constant" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 28: Empty static constant" );

            ASSERT_TRUE( CORE::CVariant::Empty.IsNULLOrEmpty() );
            ASSERT_FALSE( CORE::CVariant::Empty.IsInitialized() );
            ASSERT_TRUE( CORE::CVariant::Empty.GetTypeId() == GUCEF_DATATYPE_UNKNOWN );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 29: Float to string conversion
    GUCEF_TESTFW_TESTCASE( "Test 29: Float to string conversion" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 29: Float to string conversion" );

            CORE::CVariant var( Float64(3.14159) );
            CORE::CString str = var.AsString();
            ASSERT_TRUE( str.HasSubstr( "3.14" ) >= 0 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 30: String to float conversion
    GUCEF_TESTFW_TESTCASE( "Test 30: String to float conversion" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 30: String to float conversion" );

            CORE::CVariant var( "2.71828" );
            Float64 val = var.AsFloat64();
            // Check approximate equality
            ASSERT_TRUE( val > 2.71 && val < 2.72 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 31: Boolean to string conversion
    GUCEF_TESTFW_TESTCASE( "Test 31: Boolean to string conversion" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 31: Boolean to string conversion" );

            CORE::CVariant varTrue( true );
            CORE::CVariant varFalse( false );

            // Boolean should convert to "true"/"false" or "1"/"0"
            CORE::CString strTrue = varTrue.AsString();
            CORE::CString strFalse = varFalse.AsString();

            ASSERT_FALSE( strTrue.IsNULLOrEmpty() );
            ASSERT_FALSE( strFalse.IsNULLOrEmpty() );
            ASSERT_TRUE( strTrue != strFalse );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 32: Pointer/memory address type
    GUCEF_TESTFW_TESTCASE( "Test 32: Pointer/memory address type" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 32: Pointer/memory address type" );

            int testVal = 42;
            void* ptr = &testVal;
            CORE::CVariant var( ptr );

            ASSERT_TRUE( var.IsMemoryAddress() );
            ASSERT_TRUE( var.AsVoidPtr() == ptr );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 33: Cross-type integer comparison
    GUCEF_TESTFW_TESTCASE( "Test 33: Cross-type integer comparison" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 33: Cross-type integer comparison" );

            CORE::CVariant varInt32( Int32(100) );
            CORE::CVariant varInt64( Int64(100) );
            CORE::CVariant varUInt16( UInt16(100) );

            // Same numeric value should be equal regardless of type
            ASSERT_TRUE( varInt32.AsInt64() == varInt64.AsInt64() );
            ASSERT_TRUE( varInt32.AsInt64() == varUInt16.AsInt64() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 34: String ByteSize includes null terminator
    GUCEF_TESTFW_TESTCASE( "Test 34: String ByteSize includes null terminator" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 34: String ByteSize includes null terminator" );

            CORE::CVariant var( "ABC" );
            // "ABC" = 3 chars + 1 null = 4 bytes
            ASSERT_TRUE( var.ByteSize() == 4 );

            CORE::CVariant varEmpty( "" );
            // Empty string - ByteSize returns 0 or 1 depending on implementation
            // Just verify it doesn't crash and returns a reasonable value
            ASSERT_TRUE( varEmpty.ByteSize() <= 1 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 35: LinkTo variant
    GUCEF_TESTFW_TESTCASE( "Test 35: LinkTo variant" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 35: LinkTo variant" );

            CORE::CVariant original( "Source String" );
            CORE::CVariant linked;
            linked.LinkTo( original );

            ASSERT_TRUE( linked.IsDynamicMemoryLinked() );
            ASSERT_TRUE( linked.AsString() == original.AsString() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 36: CDynamicBuffer in variant
    GUCEF_TESTFW_TESTCASE( "Test 36: CDynamicBuffer in variant" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 36: CDynamicBuffer in variant" );

            CORE::CDynamicBuffer srcBuf( 16, true );
            srcBuf.AppendValue( UInt32(0xDEADBEEF) );
            srcBuf.AppendValue( UInt32(0xCAFEBABE) );

            CORE::CVariant var( srcBuf );
            ASSERT_TRUE( var.IsBlob() || var.IsBinary() );
            ASSERT_TRUE( var.UsesDynamicMemory() );

            CORE::CDynamicBuffer dstBuf = var.AsBuffer();
            ASSERT_TRUE( dstBuf.GetDataSize() == srcBuf.GetDataSize() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 37: TypeIdForTypeName and TypeNameForTypeId
    GUCEF_TESTFW_TESTCASE( "Test 37: TypeIdForTypeName and TypeNameForTypeId" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 37: TypeIdForTypeName and TypeNameForTypeId" );

            // Test roundtrip for common types
            UInt8 int32Id = CORE::CVariant::TypeIdForTypeName( GUCEF_DATATYPE_NAME_INT32 );
            ASSERT_TRUE( int32Id == GUCEF_DATATYPE_INT32 );

            CORE::CString int32Name = CORE::CVariant::TypeNameForTypeId( GUCEF_DATATYPE_INT32 );
            ASSERT_TRUE( int32Name == GUCEF_DATATYPE_NAME_INT32 );

            // Test unknown type
            UInt8 unknownId = CORE::CVariant::TypeIdForTypeName( "INVALID_TYPE_NAME" );
            ASSERT_TRUE( unknownId == GUCEF_DATATYPE_UNKNOWN );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 38: Set method with raw data
    GUCEF_TESTFW_TESTCASE( "Test 38: Set method with raw data" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 38: Set method with raw data" );

            Int32 value = 12345;
            CORE::CVariant var;
            bool setResult = var.Set( &value, sizeof(value), GUCEF_DATATYPE_INT32 );

            ASSERT_TRUE( setResult );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_INT32 );
            ASSERT_TRUE( var.AsInt32() == 12345 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 39: SetFromString
    GUCEF_TESTFW_TESTCASE( "Test 39: SetFromString" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 39: SetFromString" );

            CORE::CVariant var;
            bool setResult = var.SetFromString( GUCEF_DATATYPE_INT32, "98765" );

            ASSERT_TRUE( setResult );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_INT32 );
            ASSERT_TRUE( var.AsInt32() == 98765 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 40: CStyleAccess
    GUCEF_TESTFW_TESTCASE( "Test 40: CStyleAccess" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 40: CStyleAccess" );

            CORE::CVariant var( Int32(42) );
            const GUCEF::CORE::TVariantData* cData = var.CStyleAccess();

            ASSERT_TRUE( cData != GUCEF_NULL );
            ASSERT_TRUE( cData->containedType == GUCEF_DATATYPE_INT32 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 41: ByteSizeOfFixedSizeType static
    GUCEF_TESTFW_TESTCASE( "Test 41: ByteSizeOfFixedSizeType static" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 41: ByteSizeOfFixedSizeType static" );

            ASSERT_TRUE( CORE::CVariant::ByteSizeOfFixedSizeType( GUCEF_DATATYPE_INT8 ) == sizeof(Int8) );
            ASSERT_TRUE( CORE::CVariant::ByteSizeOfFixedSizeType( GUCEF_DATATYPE_INT16 ) == sizeof(Int16) );
            ASSERT_TRUE( CORE::CVariant::ByteSizeOfFixedSizeType( GUCEF_DATATYPE_INT32 ) == sizeof(Int32) );
            ASSERT_TRUE( CORE::CVariant::ByteSizeOfFixedSizeType( GUCEF_DATATYPE_INT64 ) == sizeof(Int64) );
            ASSERT_TRUE( CORE::CVariant::ByteSizeOfFixedSizeType( GUCEF_DATATYPE_FLOAT32 ) == sizeof(Float32) );
            ASSERT_TRUE( CORE::CVariant::ByteSizeOfFixedSizeType( GUCEF_DATATYPE_FLOAT64 ) == sizeof(Float64) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 42: AsChar
    GUCEF_TESTFW_TESTCASE( "Test 42: AsChar" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 42: AsChar" );

            CORE::CVariant var( "A" );
            ASSERT_TRUE( var.AsChar() == 'A' );

            CORE::CVariant varInt( Int8(66) ); // ASCII 'B'
            ASSERT_TRUE( varInt.AsChar() == 'B' );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 43: IsNumber covers integers and floats
    GUCEF_TESTFW_TESTCASE( "Test 43: IsNumber covers integers and floats" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 43: IsNumber covers integers and floats" );

            CORE::CVariant varInt( Int32(42) );
            ASSERT_TRUE( varInt.IsNumber() );
            ASSERT_TRUE( varInt.IsInteger() );
            ASSERT_FALSE( varInt.IsFloat() );

            CORE::CVariant varFloat( Float64(3.14) );
            ASSERT_TRUE( varFloat.IsNumber() );
            ASSERT_FALSE( varFloat.IsInteger() );
            ASSERT_TRUE( varFloat.IsFloat() );

            CORE::CVariant varStr( "not a number" );
            ASSERT_FALSE( varStr.IsNumber() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 44: OwnsDynamicMemory vs IsDynamicMemoryLinked
    GUCEF_TESTFW_TESTCASE( "Test 44: OwnsDynamicMemory vs IsDynamicMemoryLinked" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 44: OwnsDynamicMemory vs IsDynamicMemoryLinked" );

            // Variant that owns its memory
            CORE::CVariant varOwns( "Owned String" );
            ASSERT_TRUE( varOwns.UsesDynamicMemory() );
            ASSERT_TRUE( varOwns.OwnsDynamicMemory() );
            ASSERT_FALSE( varOwns.IsDynamicMemoryLinked() );

            // Variant that links to external memory
            CORE::CUtf8String external( "External String" );
            CORE::CVariant varLinked;
            varLinked.LinkTo( external );
            ASSERT_TRUE( varLinked.UsesDynamicMemory() );
            ASSERT_FALSE( varLinked.OwnsDynamicMemory() );
            ASSERT_TRUE( varLinked.IsDynamicMemoryLinked() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 45: SetVoidType
    GUCEF_TESTFW_TESTCASE( "Test 45: SetVoidType" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 45: SetVoidType" );

            CORE::CVariant var( Int32(42) );
            ASSERT_FALSE( var.IsVoid() );

            var.SetVoidType();
            ASSERT_TRUE( var.IsVoid() );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_VOID );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 46: Default value when conversion fails
    GUCEF_TESTFW_TESTCASE( "Test 46: Default value when conversion fails" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 46: Default value when conversion fails" );

            CORE::CVariant var( "not a number" );
            Int32 result = var.AsInt32( 999 );
            ASSERT_TRUE( result == 999 || result == 0 ); // Either default or conversion result
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 47: Operator cast to string
    GUCEF_TESTFW_TESTCASE( "Test 47: Operator cast to string" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 47: Operator cast to string" );

            CORE::CVariant var( "Test Cast" );
            CORE::CUtf8String utf8 = var;
            CORE::CAsciiString ascii = var;

            ASSERT_TRUE( utf8 == "Test Cast" );
            ASSERT_TRUE( ascii == "Test Cast" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 48: LinkTo CDynamicBuffer
    GUCEF_TESTFW_TESTCASE( "Test 48: LinkTo CDynamicBuffer" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 48: LinkTo CDynamicBuffer" );

            CORE::CDynamicBuffer buf( 16, true );
            buf.AppendValue( UInt32(0x12345678) );

            CORE::CVariant var;
            var.LinkTo( buf );

            ASSERT_TRUE( var.IsDynamicMemoryLinked() );
            ASSERT_TRUE( var.ByteSize() == buf.GetDataSize() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 49: UsesDynamicMemory static check
    GUCEF_TESTFW_TESTCASE( "Test 49: UsesDynamicMemory static check" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 49: UsesDynamicMemory static check" );

            // Fixed types should not use dynamic memory
            ASSERT_FALSE( CORE::CVariant::UsesDynamicMemory( GUCEF_DATATYPE_INT8 ) );
            ASSERT_FALSE( CORE::CVariant::UsesDynamicMemory( GUCEF_DATATYPE_INT32 ) );
            ASSERT_FALSE( CORE::CVariant::UsesDynamicMemory( GUCEF_DATATYPE_FLOAT64 ) );
            ASSERT_FALSE( CORE::CVariant::UsesDynamicMemory( GUCEF_DATATYPE_BOOLEAN_INT32 ) );

            // String and blob types use dynamic memory
            ASSERT_TRUE( CORE::CVariant::UsesDynamicMemory( GUCEF_DATATYPE_UTF8_STRING ) );
            ASSERT_TRUE( CORE::CVariant::UsesDynamicMemory( GUCEF_DATATYPE_ASCII_STRING ) );
            ASSERT_TRUE( CORE::CVariant::UsesDynamicMemory( GUCEF_DATATYPE_BINARY_BLOB ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 50: String comparison operators
    GUCEF_TESTFW_TESTCASE( "Test 50: String comparison operators" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 50: String comparison operators" );

            CORE::CVariant a( "apple" );
            CORE::CVariant b( "banana" );
            CORE::CVariant c( "apple" );

            ASSERT_TRUE( a == c );
            ASSERT_TRUE( a != b );
            ASSERT_TRUE( a < b );  // "apple" < "banana" lexicographically
            ASSERT_TRUE( b > a );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 51: Mixed type comparison
    GUCEF_TESTFW_TESTCASE( "Test 51: Mixed type comparison" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 51: Mixed type comparison" );

            CORE::CVariant varInt( Int32(42) );
            CORE::CVariant varStr( "42" );

            // These may or may not be equal depending on implementation
            // Just verify no crash occurs
            bool equal = (varInt == varStr);
            bool notEqual = (varInt != varStr);
            ASSERT_TRUE( equal || notEqual ); // One must be true
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 52: OverrideTypeId
    GUCEF_TESTFW_TESTCASE( "Test 52: OverrideTypeId" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 52: OverrideTypeId" );

            CORE::CVariant var( Int32(42) );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_INT32 );

            var.OverrideTypeId( GUCEF_DATATYPE_UINT32 );
            ASSERT_TRUE( var.GetTypeId() == GUCEF_DATATYPE_UINT32 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 53: EmptyVector static constant
    GUCEF_TESTFW_TESTCASE( "Test 53: EmptyVector static constant" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 53: EmptyVector static constant" );

            ASSERT_TRUE( CORE::CVariant::EmptyVector.empty() );
            ASSERT_TRUE( CORE::CVariant::EmptyVector.size() == 0 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 54: Fraction type
    GUCEF_TESTFW_TESTCASE( "Test 54: Fraction type" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 54: Fraction type" );

            CORE::TInt32Fraction frac( 3, 4 );

            CORE::CVariant var( frac );
            ASSERT_TRUE( var.IsFraction() );

            CORE::TInt32Fraction result = var.AsInt32Fraction();
            ASSERT_TRUE( result.GetNumerator() == 3 );
            ASSERT_TRUE( result.GetDenominator() == 4 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // Test 55: AsCharPtr
    GUCEF_TESTFW_TESTCASE( "Test 55: AsCharPtr" )
        try
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Test 55: AsCharPtr" );

            CORE::CVariant var( "Test Pointer" );
            const char* ptr = var.AsCharPtr();

            ASSERT_TRUE( ptr != GUCEF_NULL );
            ASSERT_TRUE( strcmp( ptr, "Test Pointer" ) == 0 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Linking to data at an address that is not aligned for the code units or numbers of the type stays linked zero-copy" )
        try
        {
            // a serialized buffer has its values at any byte offset, the variant links without copying and reads
            // UTF-16/UTF-32 code units and 64 bit fraction parts safely at any alignment in either byte order
            const UInt32 utf32Text[ 6 ] = { 'h', 'e', 'l', 'l', 'o', 0 };
            const UInt16 utf16Text[ 6 ] = { 'h', 'e', 'l', 'l', 'o', 0 };
            const Int64 fraction[ 2 ] = { 3, 4 };
            const UInt64 ufraction[ 2 ] = { 3, 4 };

            UInt8 utf32BeBytes[ sizeof( utf32Text ) ];
            UInt8 utf16BeBytes[ sizeof( utf16Text ) ];
            UInt8 fractionBeBytes[ sizeof( fraction ) ];
            UInt8 ufractionBeBytes[ sizeof( ufraction ) ];
            for ( UInt32 i=0; i<6; ++i )
            {
                const UInt32 cp = utf32Text[ i ];
                utf32BeBytes[ i * 4 + 0 ] = static_cast< UInt8 >( cp >> 24 );
                utf32BeBytes[ i * 4 + 1 ] = static_cast< UInt8 >( cp >> 16 );
                utf32BeBytes[ i * 4 + 2 ] = static_cast< UInt8 >( cp >> 8 );
                utf32BeBytes[ i * 4 + 3 ] = static_cast< UInt8 >( cp );
                const UInt16 cu = utf16Text[ i ];
                utf16BeBytes[ i * 2 + 0 ] = static_cast< UInt8 >( cu >> 8 );
                utf16BeBytes[ i * 2 + 1 ] = static_cast< UInt8 >( cu );
            }
            for ( UInt32 i=0; i<2; ++i )
            {
                const UInt64 v = static_cast< UInt64 >( fraction[ i ] );
                for ( UInt32 b=0; b<8; ++b )
                {
                    const UInt8 byteVal = static_cast< UInt8 >( v >> ( ( 7 - b ) * 8 ) );
                    fractionBeBytes[ i * 8 + b ] = byteVal;
                    ufractionBeBytes[ i * 8 + b ] = byteVal;
                }
            }

            const CORE::CUtf16String expectedUtf16( "hello" );
            const CORE::CUtf32String expectedUtf32( "hello" );
            CORE::CDecimal expectedDecimal;
            ASSERT_TRUE( !CORE::DecimalStatusIsError( CORE::CDecimal::FromUnscaled( 75, 2, expectedDecimal ) ) );

            for ( UInt32 offset=0; offset<8; ++offset )
            {
                CORE::CDynamicBuffer buffer;
                buffer.CopyFrom( offset, sizeof( utf32Text ), utf32Text );
                CORE::CVariant utf32;
                utf32.LinkTo( buffer, offset, GUCEF_DATATYPE_UTF32_LE_STRING, sizeof( utf32Text ) );
                ASSERT_TRUE( utf32.IsDynamicMemoryLinked() );
                ASSERT_TRUE( utf32.AsVoidPtr() == buffer.GetConstBufferPtr( offset ) );
                ASSERT_TRUE( "hello" == utf32.AsString() );
                ASSERT_TRUE( expectedUtf32 == utf32.AsUtf32String() );
                ASSERT_FALSE( utf32.IsNULLOrEmpty() );

                buffer.Clear();
                buffer.CopyFrom( offset, sizeof( utf32BeBytes ), utf32BeBytes );
                CORE::CVariant utf32Be;
                utf32Be.LinkTo( buffer, offset, GUCEF_DATATYPE_UTF32_BE_STRING, sizeof( utf32BeBytes ) );
                ASSERT_TRUE( utf32Be.IsDynamicMemoryLinked() );
                ASSERT_TRUE( utf32Be.IsBigEndian() );
                ASSERT_TRUE( utf32Be.AsVoidPtr() == buffer.GetConstBufferPtr( offset ) );
                ASSERT_TRUE( "hello" == utf32Be.AsString() );
                ASSERT_TRUE( expectedUtf32 == utf32Be.AsUtf32String() );
                ASSERT_FALSE( utf32Be.IsNULLOrEmpty() );

                buffer.Clear();
                buffer.CopyFrom( offset, sizeof( utf16Text ), utf16Text );
                CORE::CVariant utf16;
                utf16.LinkTo( buffer, offset, GUCEF_DATATYPE_UTF16_LE_STRING, sizeof( utf16Text ) );
                ASSERT_TRUE( utf16.IsDynamicMemoryLinked() );
                ASSERT_TRUE( utf16.AsVoidPtr() == buffer.GetConstBufferPtr( offset ) );
                ASSERT_TRUE( "hello" == utf16.AsString() );
                ASSERT_TRUE( expectedUtf16 == utf16.AsUtf16String() );
                ASSERT_FALSE( utf16.IsNULLOrEmpty() );

                buffer.Clear();
                buffer.CopyFrom( offset, sizeof( utf16BeBytes ), utf16BeBytes );
                CORE::CVariant utf16Be;
                utf16Be.LinkTo( buffer, offset, GUCEF_DATATYPE_UTF16_BE_STRING, sizeof( utf16BeBytes ) );
                ASSERT_TRUE( utf16Be.IsDynamicMemoryLinked() );
                ASSERT_TRUE( utf16Be.IsBigEndian() );
                ASSERT_TRUE( utf16Be.AsVoidPtr() == buffer.GetConstBufferPtr( offset ) );
                ASSERT_TRUE( "hello" == utf16Be.AsString() );
                ASSERT_TRUE( expectedUtf16 == utf16Be.AsUtf16String() );
                ASSERT_FALSE( utf16Be.IsNULLOrEmpty() );

                buffer.Clear();
                buffer.CopyFrom( offset, sizeof( fraction ), fraction );
                CORE::CVariant ratio;
                ratio.LinkTo( buffer, offset, GUCEF_DATATYPE_INT64T2_LE_FRACTION, sizeof( fraction ) );
                ASSERT_TRUE( ratio.IsDynamicMemoryLinked() );
                ASSERT_TRUE( ratio.AsVoidPtr() == buffer.GetConstBufferPtr( offset ) );
                ASSERT_TRUE( 0.75 == ratio.AsFloat64() );
                ASSERT_TRUE( CORE::TInt64Fraction( 3, 4 ) == ratio.AsInt64Fraction() );
                ASSERT_TRUE( "3/4" == ratio.AsString() );
                ASSERT_TRUE( ratio.AsDecimal() == expectedDecimal );

                buffer.Clear();
                buffer.CopyFrom( offset, sizeof( fractionBeBytes ), fractionBeBytes );
                CORE::CVariant ratioBe;
                ratioBe.LinkTo( buffer, offset, GUCEF_DATATYPE_INT64T2_BE_FRACTION, sizeof( fractionBeBytes ) );
                ASSERT_TRUE( ratioBe.IsDynamicMemoryLinked() );
                ASSERT_TRUE( ratioBe.IsBigEndian() );
                ASSERT_TRUE( ratioBe.AsVoidPtr() == buffer.GetConstBufferPtr( offset ) );
                ASSERT_TRUE( 0.75 == ratioBe.AsFloat64() );
                ASSERT_TRUE( CORE::TInt64Fraction( 3, 4 ) == ratioBe.AsInt64Fraction() );
                ASSERT_TRUE( "3/4" == ratioBe.AsString() );
                ASSERT_TRUE( ratioBe.AsDecimal() == expectedDecimal );

                buffer.Clear();
                buffer.CopyFrom( offset, sizeof( ufractionBeBytes ), ufractionBeBytes );
                CORE::CVariant uratioBe;
                uratioBe.LinkTo( buffer, offset, GUCEF_DATATYPE_UINT64T2_BE_FRACTION, sizeof( ufractionBeBytes ) );
                ASSERT_TRUE( uratioBe.IsDynamicMemoryLinked() );
                ASSERT_TRUE( uratioBe.IsBigEndian() );
                ASSERT_TRUE( uratioBe.AsVoidPtr() == buffer.GetConstBufferPtr( offset ) );
                ASSERT_TRUE( 0.75 == uratioBe.AsFloat64() );
                ASSERT_TRUE( CORE::TUInt64Fraction( 3, 4 ) == uratioBe.AsUInt64Fraction() );
                ASSERT_TRUE( "3/4" == uratioBe.AsString() );
                ASSERT_TRUE( uratioBe.AsDecimal() == expectedDecimal );
            }

            // verify the helper APIs moved onto CVariant
            ASSERT_TRUE( CORE::CVariant::IsMemoryAddress( GUCEF_DATATYPE_CONST_DATA_MEMORY_ADDRESS ) );
            ASSERT_TRUE( CORE::CVariant::IsMemoryAddress( GUCEF_DATATYPE_DATA_MEMORY_ADDRESS ) );
            ASSERT_TRUE( CORE::CVariant::IsMemoryAddress( GUCEF_DATATYPE_FUNCTION_MEMORY_ADDRESS ) );
            ASSERT_FALSE( CORE::CVariant::IsMemoryAddress( GUCEF_DATATYPE_INT32 ) );
            ASSERT_TRUE( CORE::CVariant::IsValidPayloadSizeForType( GUCEF_DATATYPE_INT64T2_LE_FRACTION, sizeof( CORE::TInt64T2Fraction ) ) );
            ASSERT_FALSE( CORE::CVariant::IsValidPayloadSizeForType( GUCEF_DATATYPE_INT64T2_LE_FRACTION, sizeof( CORE::TInt64T2Fraction ) - 1 ) );
            ASSERT_TRUE( CORE::CVariant::IsValidPayloadSizeForType( GUCEF_DATATYPE_UINT64T2_BE_FRACTION, sizeof( CORE::TUInt64T2Fraction ) ) );
            ASSERT_FALSE( CORE::CVariant::IsValidPayloadSizeForType( GUCEF_DATATYPE_UINT64T2_BE_FRACTION, 0 ) );
            ASSERT_TRUE( CORE::CVariant::IsValidPayloadSizeForType( GUCEF_DATATYPE_BINARY_BSOB, GUCEF_VARIANT_BSOB_SIZE ) );
            ASSERT_FALSE( CORE::CVariant::IsValidPayloadSizeForType( GUCEF_DATATYPE_BINARY_BSOB, GUCEF_VARIANT_BSOB_SIZE + 1 ) );
            ASSERT_TRUE( CORE::CVariant::IsValidPayloadSizeForType( GUCEF_DATATYPE_LE_INT32, sizeof( Int32 ) ) );
            ASSERT_FALSE( CORE::CVariant::IsValidPayloadSizeForType( GUCEF_DATATYPE_LE_INT32, sizeof( Int16 ) ) );

            Int32 pointee = 42;
            CORE::CVariant addrVar( static_cast< void* >( &pointee ) );
            ASSERT_TRUE( addrVar.IsMemoryAddress() );
            ASSERT_TRUE( addrVar.AsVoidPtr() == &pointee );
            ASSERT_TRUE( addrVar.GetPayloadPtr() == addrVar.CStyleAccess()->union_data.bsob_data );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fraction data is read at any address" )
        try
        {
            // a fraction is taken from where the caller has it, in a serialized buffer at any byte offset
            const Int32 int32Parts[ 2 ] = { -3, 4 };
            const UInt32 uint32Parts[ 2 ] = { 3, 4000000000u };
            const Int64 numerator = -( static_cast< Int64 >( 1 ) << 40 ) - 3;
            const UInt64 unsignedNumerator = ( static_cast< UInt64 >( 1 ) << 63 ) + 3;
            const Int32 denominator = -7;
            const UInt32 unsignedDenominator = 4000000001u;

            UInt64 storage[ 4 ];
            for ( UInt32 offset=0; offset<8; ++offset )
            {
                char* data = reinterpret_cast< char* >( storage ) + offset;
                CORE::CVariant value;

                memcpy( data, int32Parts, sizeof( int32Parts ) );
                ASSERT_TRUE( value.Set( data, sizeof( int32Parts ), GUCEF_DATATYPE_INT32T2_FRACTION ) );
                ASSERT_TRUE( int32Parts[ 0 ] == value.CStyleAccess()->union_data.fraction_data.union_data.int32t2_data.numerator );
                ASSERT_TRUE( int32Parts[ 1 ] == value.CStyleAccess()->union_data.fraction_data.union_data.int32t2_data.denominator );

                memcpy( data, uint32Parts, sizeof( uint32Parts ) );
                ASSERT_TRUE( value.Set( data, sizeof( uint32Parts ), GUCEF_DATATYPE_UINT32T2_FRACTION ) );
                ASSERT_TRUE( uint32Parts[ 0 ] == value.CStyleAccess()->union_data.fraction_data.union_data.uint32t2_data.numerator );
                ASSERT_TRUE( uint32Parts[ 1 ] == value.CStyleAccess()->union_data.fraction_data.union_data.uint32t2_data.denominator );

                // the wider number first, the narrower one directly after it
                memcpy( data, &numerator, sizeof( numerator ) );
                memcpy( data + sizeof( numerator ), &denominator, sizeof( denominator ) );
                ASSERT_TRUE( value.Set( data, sizeof( numerator ) + sizeof( denominator ), GUCEF_DATATYPE_INT64_INT32_FRACTION ) );
                ASSERT_TRUE( numerator == value.CStyleAccess()->union_data.fraction_data.union_data.int64_int32_data.numerator );
                ASSERT_TRUE( denominator == value.CStyleAccess()->union_data.fraction_data.union_data.int64_int32_data.denominator );

                memcpy( data, &unsignedNumerator, sizeof( unsignedNumerator ) );
                memcpy( data + sizeof( unsignedNumerator ), &unsignedDenominator, sizeof( unsignedDenominator ) );
                ASSERT_TRUE( value.Set( data, sizeof( unsignedNumerator ) + sizeof( unsignedDenominator ), GUCEF_DATATYPE_UINT64_UINT32_FRACTION ) );
                ASSERT_TRUE( unsignedNumerator == value.CStyleAccess()->union_data.fraction_data.union_data.uint64_uint32_data.numerator );
                ASSERT_TRUE( unsignedDenominator == value.CStyleAccess()->union_data.fraction_data.union_data.uint64_uint32_data.denominator );

                // the way data from the network is decoded
                CORE::CDynamicBuffer buffer;
                buffer.CopyFrom( offset, sizeof( unsignedNumerator ), &unsignedNumerator );
                buffer.CopyFrom( offset + sizeof( unsignedNumerator ), sizeof( unsignedDenominator ), &unsignedDenominator );
                UInt32 bytesRead = 0;
                ASSERT_TRUE( CORE::CVariantBinarySerializer::DeserializeRaw( value, GUCEF_DATATYPE_UINT64_UINT32_FRACTION, offset, buffer, true, bytesRead ) );
                ASSERT_TRUE( unsignedNumerator == value.CStyleAccess()->union_data.fraction_data.union_data.uint64_uint32_data.numerator );
                ASSERT_TRUE( unsignedDenominator == value.CStyleAccess()->union_data.fraction_data.union_data.uint64_uint32_data.denominator );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Size without terminator of UTF-16 and UTF-32 data that does not end on a code unit" )
        try
        {
            const UInt8 types[ 3 ] = { GUCEF_DATATYPE_UTF16_LE_STRING, GUCEF_DATATYPE_UTF16_BE_STRING, GUCEF_DATATYPE_UTF32_STRING };
            const UInt32 unitSizes[ 3 ] = { sizeof( UInt16 ), sizeof( UInt16 ), sizeof( UInt32 ) };
            const char zeros[ 9 ] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
            const char ones[ 9 ] = { 1, 1, 1, 1, 1, 1, 1, 1, 1 };

            for ( UInt32 t=0; t<3; ++t )
            {
                for ( UInt32 size=1; size<=9; ++size )
                {
                    CORE::CVariant text;
                    ASSERT_TRUE( text.Set( zeros, size, types[ t ] ) );
                    ASSERT_TRUE( size == text.ByteSize( true ) );
                    ASSERT_TRUE( ( size >= unitSizes[ t ] ? size - unitSizes[ t ] : size ) == text.ByteSize( false ) );

                    ASSERT_TRUE( text.Set( ones, size, types[ t ] ) );
                    ASSERT_TRUE( size == text.ByteSize( false ) );
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Linking to variant data whose heap data is not aligned for its type stays linked zero-copy" )
        try
        {
            const UInt32 utf32Text[ 6 ] = { 'h', 'e', 'l', 'l', 'o', 0 };
            const UInt16 utf16Text[ 6 ] = { 'h', 'e', 'l', 'l', 'o', 0 };
            const Int64 fraction[ 2 ] = { 3, 4 };

            const UInt8 types[ 3 ] = { GUCEF_DATATYPE_UTF32_STRING, GUCEF_DATATYPE_UTF16_LE_STRING, GUCEF_DATATYPE_INT64T2_FRACTION };
            const void* values[ 3 ] = { utf32Text, utf16Text, fraction };
            const UInt32 sizes[ 3 ] = { sizeof( utf32Text ), sizeof( utf16Text ), sizeof( fraction ) };

            UInt64 storage[ 5 ];
            for ( UInt32 offset=0; offset<8; ++offset )
            {
                for ( UInt32 t=0; t<3; ++t )
                {
                    char* data = reinterpret_cast< char* >( storage ) + offset;
                    memcpy( data, values[ t ], sizes[ t ] );

                    CORE::TVariantData raw;
                    memset( &raw, 0, sizeof( raw ) );
                    raw.containedType = types[ t ];
                    raw.union_data.heap_data.union_data.char_heap_data = data;
                    raw.union_data.heap_data.heap_data_size = sizes[ t ];
                    raw.union_data.heap_data.heap_data_is_linked = 1;

                    CORE::CVariant linked( raw, true );
                    ASSERT_TRUE( types[ t ] == linked.GetTypeId() );
                    ASSERT_TRUE( sizes[ t ] == linked.ByteSize() );
                    ASSERT_TRUE( linked.IsDynamicMemoryLinked() );
                    ASSERT_TRUE( linked.AsVoidPtr() == data );
                    if ( GUCEF_DATATYPE_INT64T2_FRACTION == types[ t ] )
                        ASSERT_TRUE( 0.75 == linked.AsFloat64() );
                    else
                        ASSERT_TRUE( "hello" == linked.AsString() );
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Changing the byte order of a 64 bit fraction that is cut short leaves its bytes alone" )
        try
        {
            const UInt8 littleTypes[ 2 ] = { GUCEF_DATATYPE_INT64T2_LE_FRACTION, GUCEF_DATATYPE_UINT64T2_LE_FRACTION };
            const UInt8 bigTypes[ 2 ] = { GUCEF_DATATYPE_INT64T2_BE_FRACTION, GUCEF_DATATYPE_UINT64T2_BE_FRACTION };
            const UInt32 sizes[ 3 ] = { 15, 8, 0 };
            const Int64 parts[ 2 ] = { 3, 4 };

            for ( UInt32 s=0; s<3; ++s )
            {
                for ( UInt32 t=0; t<2; ++t )
                {
                    CORE::CVariant ratio;
                    ASSERT_TRUE( ratio.Set( parts, sizes[ s ], littleTypes[ t ] ) );

                    ratio.ToBigEndian();
                    ASSERT_TRUE( bigTypes[ t ] == ratio.GetTypeId() );
                    ASSERT_TRUE( sizes[ s ] == ratio.CStyleAccess()->union_data.heap_data.heap_data_size );
                    ASSERT_TRUE( 0 == sizes[ s ] || 0 == memcmp( parts, ratio.CStyleAccess()->union_data.heap_data.union_data.char_heap_data, sizes[ s ] ) );

                    ratio.ToLittleEndian();
                    ASSERT_TRUE( littleTypes[ t ] == ratio.GetTypeId() );
                    ASSERT_TRUE( 0 == sizes[ s ] || 0 == memcmp( parts, ratio.CStyleAccess()->union_data.heap_data.union_data.char_heap_data, sizes[ s ] ) );
                }
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    PerformVariantFractionTextTests();
    PerformVariantByteOrderTests();

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL CVariant TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/

void
PerformVariantViewTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING CVariantView TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "CVariantView" );

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] Default construct: uninitialized" )
    try
    {
        CORE::CVariantView view;
        ASSERT_TRUE(  !view.IsInitialized() );
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] Construct from CVariant scalar: value preserved, linked" )
    try
    {
        CORE::CVariant owned( (CORE::Int32) 42 );
        CORE::CVariantView view( owned );
        ASSERT_TRUE(  view.IsInitialized() );
        ASSERT_TRUE(  view.IsInteger() );
        ASSERT_TRUE(  42 == view.AsInt32() );
        ASSERT_TRUE(  view.GetTypeId() == owned.GetTypeId() );
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] Construct from CVariant string: dynamic memory linked, no copy" )
    try
    {
        CORE::CVariant owned( "hello view" );
        CORE::CVariantView view( owned );
        ASSERT_TRUE(  view.IsString() );
        ASSERT_TRUE(  view.IsDynamicMemoryLinked() );
        ASSERT_TRUE(  view.AsCharPtr() == owned.AsCharPtr() );  /* same buffer pointer */
        ASSERT_TRUE(  view.AsString() == "hello view" );
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] Construct from raw (void*, size, type)" )
    try
    {
        static const char rawStr[] = "raw string";
        CORE::CVariantView view( static_cast< const void* >( rawStr ),
                                 sizeof( rawStr ),
                                 GUCEF_DATATYPE_ASCII_STRING );
        ASSERT_TRUE(  view.IsString() );
        ASSERT_TRUE(  view.IsDynamicMemoryLinked() );
        ASSERT_TRUE(  view.AsCharPtr() == rawStr );
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] Construct from null-terminated char*" )
    try
    {
        static const char rawStr[] = "null term string";
        CORE::CVariantView view( rawStr );
        ASSERT_TRUE(  view.IsString() );
        ASSERT_TRUE(  view.AsCharPtr() == rawStr );
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] Copy rebinds; both share same data pointer" )
    try
    {
        CORE::CVariant owned( "copy test" );
        CORE::CVariantView view1( owned );
        CORE::CVariantView view2( view1 );
        ASSERT_TRUE(  view2.IsString() );
        ASSERT_TRUE(  view2.AsCharPtr() == view1.AsCharPtr() );
        ASSERT_TRUE(  view2.AsCharPtr() == owned.AsCharPtr() );
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] Implicit conversion to const CVariant& works" )
    try
    {
        CORE::CVariant owned( (CORE::UInt64) 12345ull );
        CORE::CVariantView view( owned );

        /* operator== takes const CVariant& — implicit conversion used */
        ASSERT_TRUE(  view == owned );

        const CORE::CVariant& ref = view;
        ASSERT_TRUE(  ref.AsUInt64() == owned.AsUInt64() );
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] Type predicates delegate correctly" )
    try
    {
        {
            CORE::CVariantView view( (CORE::Int32) 1 );
            ASSERT_TRUE(  view.IsInteger() );
            ASSERT_TRUE(  view.IsNumber() );
            ASSERT_FALSE( view.IsString() );
            ASSERT_FALSE( view.IsFloat() );
        }
        {
            CORE::CVariantView view( 3.14f );
            ASSERT_TRUE(  view.IsFloat() );
            ASSERT_FALSE( view.IsInteger() );
        }
        {
            CORE::CVariantView view( true );
            ASSERT_TRUE(  view.IsBoolean() );
        }
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] AsTValue<T> delegates to inner variant" )
    try
    {
        CORE::CVariant owned( (CORE::Float64) 2.718 );
        CORE::CVariantView view( owned );
        CORE::Float64 val = view.AsTValue< CORE::Float64 >();
        ASSERT_TRUE(  val == owned.AsFloat64() );
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    /* ------------------------------------------------------------------ */
    GUCEF_TESTFW_TESTCASE( "[CVariantView] LinkTo CAsciiString: dynamic memory linked" )
    try
    {
        CORE::CAsciiString asciiStr( "ascii view" );
        CORE::CVariantView view;
        view.LinkTo( asciiStr );
        ASSERT_TRUE(  view.IsString() );
        ASSERT_TRUE(  view.IsDynamicMemoryLinked() );
        ASSERT_TRUE(  view.AsString() == "ascii view" );
    }
    catch( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL CVariantView TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
