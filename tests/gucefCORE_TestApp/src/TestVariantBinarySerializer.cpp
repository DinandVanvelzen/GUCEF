/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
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

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_CORE_CVARIANTBINARYSERIALIZER_H
#include "gucefCORE_CVariantBinarySerializer.h"
#define GUCEF_CORE_CVARIANTBINARYSERIALIZER_H
#endif /* GUCEF_CORE_CVARIANTBINARYSERIALIZER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestVariantBinarySerializer.h"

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

void
GenerateTestBinaryPayload( CORE::CDynamicBuffer& buffer, UInt32 startNum, UInt32 endNum )
{GUCEF_TRACE;

    for ( UInt32 i=startNum; i<endNum; ++i )
    {
        buffer.AppendValue( i );
    }    
}

/*-------------------------------------------------------------------------*/

void
PerformVariantBinarySerializerTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING CVariantBinarySerializer TESTS" );
    
    GUCEF_TESTFW_SUITE_SCOPE( "CVariantBinarySerializer" );

    GUCEF_TESTFW_TESTCASE( "Test: Variant serialization" )
    try
    {                              
        CORE::CDynamicBuffer buffer;
        CORE::CVariant var, var2;
        UInt32 bytesWritten = 0;
        UInt32 byteRead = 0;

        // test empty variant
        var.Clear();
        buffer.Clear();
        bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( var, 0, buffer, bytesWritten ) );
        ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
        ASSERT_TRUE( bytesWritten == 1 );
        
        byteRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, true, byteRead ) );
        ASSERT_TRUE( byteRead == bytesWritten );
        ASSERT_TRUE( byteRead == buffer.GetDataSize() );
        ASSERT_TRUE( byteRead == 1 );
        ASSERT_FALSE( var2.UsesDynamicMemory() );
        ASSERT_TRUE( var == var2 );

        // test integer variant
        var.Clear();
        var = UInt64( 1 );
        buffer.Clear();
        bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( var, 0, buffer, bytesWritten ) );
        ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
        ASSERT_TRUE( bytesWritten == 1+sizeof(UInt64) );
        
        byteRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, true, byteRead ) );
        ASSERT_TRUE( byteRead == bytesWritten );
        ASSERT_TRUE( byteRead == buffer.GetDataSize() );
        ASSERT_TRUE( byteRead == 1+sizeof(UInt64) );
        ASSERT_TRUE( var2.AsUInt64() == 1 );
        ASSERT_FALSE( var2.UsesDynamicMemory() );
        ASSERT_TRUE( var == var2 );

        // test boolean variant
        var.Clear();
        var = true;
        buffer.Clear();
        bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( var, 0, buffer, bytesWritten ) );
        ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
        ASSERT_TRUE( bytesWritten == 1+sizeof(Int32) );
        
        byteRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, true, byteRead ) );
        ASSERT_TRUE( byteRead == bytesWritten );
        ASSERT_TRUE( byteRead == buffer.GetDataSize() );
        ASSERT_TRUE( byteRead == 1+sizeof(Int32) );
        ASSERT_TRUE( var2.AsBool() );
        ASSERT_FALSE( var2.UsesDynamicMemory() );
        ASSERT_TRUE( var == var2 );

        // test float variant
        var.Clear();
        var = Float32( 1.0f );
        buffer.Clear();
        bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( var, 0, buffer, bytesWritten ) );
        ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
        ASSERT_TRUE( bytesWritten == 1+sizeof(Float32) );
        
        byteRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, true, byteRead ) );
        ASSERT_TRUE( byteRead == bytesWritten );
        ASSERT_TRUE( byteRead == buffer.GetDataSize() );
        ASSERT_TRUE( byteRead == 1+sizeof(Float32) );
        ASSERT_TRUE( var2.AsFloat32() == 1.0f );
        ASSERT_FALSE( var2.UsesDynamicMemory() );
        ASSERT_TRUE( var == var2 );

        var.Clear();
        var = Float64( 1.0 );
        buffer.Clear();
        bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( var, 0, buffer, bytesWritten ) );
        ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
        ASSERT_TRUE( bytesWritten == 1+sizeof(Float64) );
        
        byteRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, true, byteRead ) );
        ASSERT_TRUE( byteRead == bytesWritten );
        ASSERT_TRUE( byteRead == buffer.GetDataSize() );
        ASSERT_TRUE( byteRead == 1+sizeof(Float64) );
        ASSERT_TRUE( var2.AsFloat64() == 1.0 );
        ASSERT_FALSE( var2.UsesDynamicMemory() );
        ASSERT_TRUE( var == var2 );

        // test string variant
        var.Clear();
        CORE::CUtf8String utf8TestString( "this is a test - this is a test - this is a test - this is a test - this is a test - this is a test - this is a test - this is a test" );
        var = utf8TestString;
        buffer.Clear();
        bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( var, 0, buffer, bytesWritten ) );
        ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
        ASSERT_TRUE( bytesWritten == 1+sizeof(UInt32)+utf8TestString.ByteSize() );
        
        byteRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, true, byteRead ) );
        ASSERT_TRUE( byteRead == bytesWritten );
        ASSERT_TRUE( byteRead == buffer.GetDataSize() );
        ASSERT_TRUE( byteRead == 1+sizeof(UInt32)+utf8TestString.ByteSize() );
        ASSERT_TRUE( var2.AsUtf8String() == utf8TestString );
        ASSERT_TRUE( var2.UsesDynamicMemory() );
        ASSERT_TRUE( var == var2 );

        var.Clear();
        CORE::CAsciiString asciiTestString( "this is a test - this is a test - this is a test - this is a test - this is a test - this is a test - this is a test - this is a test" );
        var = asciiTestString;
        buffer.Clear();
        bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( var, 0, buffer, bytesWritten ) );
        ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
        ASSERT_TRUE( bytesWritten == 1+sizeof(UInt32)+asciiTestString.ByteSize() );
        
        byteRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, true, byteRead ) );
        ASSERT_TRUE( byteRead == bytesWritten );
        ASSERT_TRUE( byteRead == buffer.GetDataSize() );
        ASSERT_TRUE( byteRead == 1+sizeof(UInt32)+asciiTestString.ByteSize() );
        ASSERT_TRUE( var2.AsAsciiString() == asciiTestString );
        ASSERT_TRUE( var2.UsesDynamicMemory() );
        ASSERT_TRUE( var == var2 );

        // test blob variant
        CORE::CDynamicBuffer blob;
        GenerateTestBinaryPayload( blob, 1, 100 );
        var.Clear();
        var = blob;
        buffer.Clear();
        bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( var, 0, buffer, bytesWritten ) );
        ASSERT_TRUE( bytesWritten == buffer.GetDataSize() );
        ASSERT_TRUE( bytesWritten == 1+sizeof(UInt32)+blob.GetDataSize() );
        
        byteRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, true, byteRead ) );
        ASSERT_TRUE( byteRead == bytesWritten );
        ASSERT_TRUE( byteRead == buffer.GetDataSize() );
        ASSERT_TRUE( byteRead == 1+sizeof(UInt32)+blob.GetDataSize() );
        ASSERT_TRUE( var2 == blob );
        ASSERT_TRUE( var2.UsesDynamicMemory() );
        ASSERT_TRUE( var == var2 );        
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // memory address variants serialize the address itself, not sizeof(void*) bytes at the address
    // they point to
    GUCEF_TESTFW_TESTCASE( "Test: Pointer variant round trip serializes the address itself" )
    try
    {
        Int32 pointee = 42;
        CORE::CVariant var( static_cast< void* >( &pointee ) );
        CORE::CDynamicBuffer buffer( true );
        UInt32 bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( var, 0, buffer, bytesWritten ) );

        CORE::CVariant var2;
        UInt32 bytesRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, false, bytesRead, true ) );
        ASSERT_TRUE( bytesRead == bytesWritten );
        ASSERT_TRUE( var2.GetTypeId() == var.GetTypeId() );
        ASSERT_TRUE( var2.AsVoidPtr() == static_cast< const void* >( &pointee ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // Values in a serialized stream follow each other without padding, so most of them sit at offsets their type cannot
    // be read from through a pointer of that type (undefined behaviour, a fault on CPUs that require alignment): the
    // reads have to copy. Seen as misaligned loads by UBSan before they did
    GUCEF_TESTFW_TESTCASE( "Test: Variants are read back from any offset in the buffer" )
    try
    {
        CORE::CVariant values[ 8 ];
        values[ 0 ] = CORE::CVariant( (Int8) -3 );
        values[ 1 ] = CORE::CVariant( (Int32) -123456 );
        values[ 2 ] = CORE::CVariant( (UInt64) 0x0123456789ABCDEFULL );
        values[ 3 ] = CORE::CVariant( (Float64) 2.5 );
        values[ 4 ] = CORE::CVariant( CORE::CString( "abc" ) );
        values[ 5 ] = CORE::CVariant( (UInt16) 0xBEEF );
        values[ 6 ] = CORE::CVariant( (UInt32) 0xCAFEBABE );
        values[ 7 ] = CORE::CVariant( (Int64) -9876543210LL );

        CORE::CDynamicBuffer buffer( true );
        const UInt8 lead = 0x55;
        buffer.Append( &lead, 1 );                      // the first value starts at an odd offset
        UInt32 offset = 1;
        for ( UInt32 i=0; i<8; ++i )
        {
            UInt32 bytesWritten = 0;
            ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( values[ i ], offset, buffer, bytesWritten ) );
            offset += bytesWritten;
        }

        offset = 1;
        for ( UInt32 i=0; i<8; ++i )
        {
            CORE::CVariant read;
            UInt32 bytesRead = 0;
            ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( read, offset, buffer, false, bytesRead ) );
            ASSERT_TRUE( read == values[ i ] );
            offset += bytesRead;
        }
        ASSERT_TRUE( offset == buffer.GetDataSize() );

        // and the buffer's own typed read
        ASSERT_TRUE( 0x55 == buffer.ReadValue< UInt8 >( 0 ) );
        UInt32 expected = 0;
        memcpy( &expected, static_cast< const UInt8* >( buffer.GetConstBufferPtr() ) + 1, sizeof( expected ) );
        ASSERT_TRUE( expected == buffer.ReadValue< UInt32 >( 1 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Fractions of raw bytes: a wrong size is refused and what is no fraction can be read and compared" )
    try
    {
        static const UInt8 types[] = { GUCEF_DATATYPE_INT64T2_LE_FRACTION, GUCEF_DATATYPE_INT64T2_BE_FRACTION, GUCEF_DATATYPE_UINT64T2_LE_FRACTION, GUCEF_DATATYPE_UINT64T2_BE_FRACTION,
                                       GUCEF_DATATYPE_INT32T2_LE_FRACTION, GUCEF_DATATYPE_INT32T2_BE_FRACTION, GUCEF_DATATYPE_UINT32T2_LE_FRACTION, GUCEF_DATATYPE_UINT32T2_BE_FRACTION,
                                       GUCEF_DATATYPE_INT64_INT32_LE_FRACTION, GUCEF_DATATYPE_INT64_INT32_BE_FRACTION, GUCEF_DATATYPE_UINT64_UINT32_LE_FRACTION, GUCEF_DATATYPE_UINT64_UINT32_BE_FRACTION };
        for ( UInt32 t=0; t<sizeof( types ); ++t )
        {
            const bool isDynamic = CORE::CVariant::UsesDynamicMemory( types[ t ] );
            for ( UInt32 size=0; isDynamic && size<20; ++size )
            {
                CORE::CDynamicBuffer buffer( true );
                buffer.Append( &types[ t ], 1 );
                buffer.Append( &size, 4 );
                static const UInt8 zeros[ 20 ] = { 0 };
                buffer.Append( zeros, size );
                CORE::CVariant read;
                UInt32 bytesRead = 0;
                ASSERT_TRUE( ( 16 == size ) == CORE::CVariantBinarySerializer::Deserialize( read, 0, buffer, false, bytesRead ) );
                read.AsFloat64();
                bytesRead = 0;
                ASSERT_TRUE( ( 16 == size ) == CORE::CVariantBinarySerializer::DeserializeRaw( read, types[ t ], 5, buffer, false, bytesRead, size ) );
                read.AsFloat64();
            }

            // the parts are all zero, all one bits, or only the highest bit in either byte order
            static const UInt8 fills[][ 2 ] = { { 0x00, 0x00 }, { 0xFF, 0xFF }, { 0x80, 0x00 }, { 0x00, 0x80 }, { 0x01, 0x00 }, { 0x00, 0x01 } };
            for ( UInt32 n=0; n<6; ++n )
            {
                for ( UInt32 d=0; d<6; ++d )
                {
                    UInt8 raw[ 16 ];
                    const UInt32 size = CORE::CVariant::ByteSizeOfFixedSizeType( types[ t ] );
                    const UInt32 total = isDynamic ? 16 : size;
                    const UInt32 first = 12 == total ? 8 : total / 2;
                    memset( raw, 0xFF == fills[ n ][ 0 ] ? 0xFF : 0, first );
                    memset( raw + first, 0xFF == fills[ d ][ 0 ] ? 0xFF : 0, sizeof( raw ) - first );
                    raw[ 0 ] = fills[ n ][ 0 ]; raw[ first - 1 ] = fills[ n ][ 1 ];
                    raw[ first ] = fills[ d ][ 0 ]; raw[ total - 1 ] = fills[ d ][ 1 ];
                    CORE::CDynamicBuffer buffer( true );
                    buffer.Append( raw, total );
                    CORE::CVariant read;
                    UInt32 bytesRead = 0;
                    ASSERT_TRUE( CORE::CVariantBinarySerializer::DeserializeRaw( read, types[ t ], 0, buffer, false, bytesRead, total ) );
                    const Float64 value = read.AsFloat64();
                    ASSERT_TRUE( !( read < read ) );
                    // the fractions of 32 bits are divided as floats: these read as infinite or as no number
                    ASSERT_TRUE( !isDynamic || ( value == value && read == read && ( 0 != d || 0.0 == value ) ) );
                    ASSERT_TRUE( 0 != d || 0.0f == read.AsFloat32() );
                    read.AsString();
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: An address in memory is refused unless the reader asks for it" )
    try
    {
        static const UInt8 types[] = { GUCEF_DATATYPE_CONST_DATA_MEMORY_ADDRESS, GUCEF_DATATYPE_DATA_MEMORY_ADDRESS, GUCEF_DATATYPE_FUNCTION_MEMORY_ADDRESS };
        for ( UInt32 t=0; t<sizeof( types ); ++t )
        {
            CORE::CDynamicBuffer buffer( true );
            buffer.Append( &types[ t ], 1 );
            static const UInt8 address[ 16 ] = { 0x40 };
            buffer.Append( address, sizeof( address ) );
            for ( UInt32 allow=0; allow<2; ++allow )
            {
                CORE::CVariant read( (Int32) 7 );
                UInt32 bytesRead = 0;
                ASSERT_TRUE( ( 1 == allow ) == CORE::CVariantBinarySerializer::Deserialize( read, 0, buffer, false, bytesRead, 1 == allow ) );
                ASSERT_TRUE( ( 1 == allow ? types[ t ] : GUCEF_DATATYPE_UNKNOWN ) == read.GetTypeId() );
                bytesRead = 0;
                ASSERT_TRUE( ( 1 == allow ) == CORE::CVariantBinarySerializer::DeserializeRaw( read, types[ t ], 1, buffer, false, bytesRead, 0, 1 == allow ) );
                ASSERT_TRUE( ( 1 == allow ? types[ t ] : GUCEF_DATATYPE_UNKNOWN ) == read.GetTypeId() );
                CORE::CDynamicBufferAccess access( buffer );
                bytesRead = 0;
                ASSERT_TRUE( ( 1 == allow ) == CORE::CVariantBinarySerializer::DeserializeRaw( read, types[ t ], access, bytesRead, 0, 1 == allow ) );
                ASSERT_TRUE( ( 1 == allow ? types[ t ] : GUCEF_DATATYPE_UNKNOWN ) == read.GetTypeId() );
            }
            CORE::CVariant read;
            UInt32 bytesRead = 0;
            ASSERT_FALSE( CORE::CVariantBinarySerializer::Deserialize( read, 0, buffer, false, bytesRead ) );
            ASSERT_FALSE( CORE::CVariantBinarySerializer::DeserializeRaw( read, types[ t ], 1, buffer, false, bytesRead ) );
            CORE::CDynamicBufferAccess access( buffer );
            ASSERT_FALSE( CORE::CVariantBinarySerializer::DeserializeRaw( read, types[ t ], access, bytesRead ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Raw values of a file: any type and any size gives a value or is refused, as from a buffer" )
    try
    {
        UInt8 raw[ 64 ];
        for ( UInt32 fill=0; fill<2; ++fill )
        {
            memset( raw, 0 == fill ? 0 : 0xFF, sizeof( raw ) );
            CORE::CDynamicBuffer buffer( true );
            buffer.Append( raw, sizeof( raw ) );
            for ( UInt32 type=0; type<256; ++type )
            {
                static const UInt32 sizes[] = { 0, 1, 3, 16, 64, 65, 0xFFFFFFFFu };
                for ( UInt32 i=0; i<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++i )
                {
                    CORE::CVariant fromBuffer;
                    CORE::CVariant fromAccess;
                    UInt32 bytesRead = 0;
                    const bool isRead = CORE::CVariantBinarySerializer::DeserializeRaw( fromBuffer, (UInt8) type, 0, buffer, false, bytesRead, sizes[ i ] );
                    CORE::CDynamicBufferAccess access( buffer );
                    bytesRead = 0;
                    ASSERT_TRUE( isRead == CORE::CVariantBinarySerializer::DeserializeRaw( fromAccess, (UInt8) type, access, bytesRead, sizes[ i ] ) );
                    ASSERT_TRUE( !isRead || ( fromAccess.GetTypeId() == fromBuffer.GetTypeId() && fromAccess.ByteSize() == fromBuffer.ByteSize() ) );
                    ASSERT_TRUE( fromAccess.AsString() == fromBuffer.AsString() );
                }
            }
        }

        // more than is read at once
        CORE::CDynamicBuffer large( true );
        large.SetDataSize( 2500000 );
        for ( UInt32 i=0; i<2500000; ++i )
            static_cast< UInt8* >( large.GetBufferPtr() )[ i ] = (UInt8) ( i * 7 + i / 251 );
        CORE::CDynamicBufferAccess access( large );
        CORE::CVariant blob;
        UInt32 bytesRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::DeserializeRaw( blob, GUCEF_DATATYPE_BINARY_BLOB, access, bytesRead, 2500000 ) );
        ASSERT_TRUE( 2500000 == bytesRead && 2500000 == blob.ByteSize() && 0 == memcmp( blob.AsVoidPtr(), large.GetConstBufferPtr(), 2500000 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Fractions of raw bytes are asked for as every fraction type without an exception" )
    try
    {
        static const UInt8 types[] = { GUCEF_DATATYPE_INT64T2_FRACTION, GUCEF_DATATYPE_UINT64T2_FRACTION, GUCEF_DATATYPE_INT32T2_FRACTION, GUCEF_DATATYPE_UINT32T2_FRACTION,
                                       GUCEF_DATATYPE_INT64_INT32_FRACTION, GUCEF_DATATYPE_UINT64_UINT32_FRACTION };
        static const Int64 parts[] = { 0, 1, -1, 2, 127, -128, 128, 255, 256, 300, 32767, -32768, 65536, 2147483647LL, -2147483647LL - 1, 4294967295LL, 4294967296LL, 9223372036854775807LL, -9223372036854775807LL - 1 };
        const UInt32 count = sizeof( parts ) / sizeof( parts[ 0 ] );
        for ( UInt32 t=0; t<sizeof( types ); ++t )
        {
            const bool isWideN = 2 != t && 3 != t;
            const bool isWideD = t < 2;
            for ( UInt32 n=0; n<count; ++n )
            {
                for ( UInt32 d=0; d<count; ++d )
                {
                    UInt8 raw[ 16 ];
                    const Int32 n32 = (Int32) parts[ n ];
                    const Int32 d32 = (Int32) parts[ d ];
                    const UInt32 sizeN = isWideN ? 8 : 4;
                    memcpy( raw, isWideN ? static_cast< const void* >( &parts[ n ] ) : &n32, sizeN );
                    memcpy( raw + sizeN, isWideD ? static_cast< const void* >( &parts[ d ] ) : &d32, isWideD ? 8 : 4 );
                    CORE::CVariant value;
                    ASSERT_TRUE( value.Set( raw, sizeN + ( isWideD ? 8 : 4 ), types[ t ] ) );
                    const bool isZero = isWideD ? 0 == parts[ d ] : 0 == d32;
                    ASSERT_TRUE( value.AsInt8Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsInt8Fraction().GetNumerator() ) );
                    ASSERT_TRUE( value.AsUInt8Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsUInt8Fraction().GetNumerator() ) );
                    ASSERT_TRUE( value.AsInt16Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsInt16Fraction().GetNumerator() ) );
                    ASSERT_TRUE( value.AsUInt16Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsUInt16Fraction().GetNumerator() ) );
                    ASSERT_TRUE( value.AsInt32Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsInt32Fraction().GetNumerator() ) );
                    ASSERT_TRUE( value.AsUInt32Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsUInt32Fraction().GetNumerator() ) );
                    ASSERT_TRUE( value.AsInt64Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsInt64Fraction().GetNumerator() ) );
                    ASSERT_TRUE( value.AsUInt64Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsUInt64Fraction().GetNumerator() ) );
                    ASSERT_TRUE( value.AsInt64Int32Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsInt64Int32Fraction().GetNumerator() ) );
                    ASSERT_TRUE( value.AsUInt64UInt32Fraction().GetDenominator() > 0 && ( !isZero || 0 == value.AsUInt64UInt32Fraction().GetNumerator() ) );
                }
            }
        }
        // each value converts like an integer does, and the result is 0/1 when that leaves no fraction
        const Int64 wide[ 2 ] = { 4294967296LL, 8589934592LL };
        const Int64 beyond[ 2 ] = { 300, 1 };
        const Int64 lost[ 2 ] = { 1, 256 };
        CORE::CVariant value;
        ASSERT_TRUE( value.Set( wide, 16, GUCEF_DATATYPE_INT64T2_FRACTION ) && CORE::TInt8Fraction( 0, 1 ) == value.AsInt8Fraction() && CORE::TInt64Fraction( 1, 2 ) == value.AsInt64Fraction() );
        ASSERT_TRUE( value.Set( beyond, 16, GUCEF_DATATYPE_INT64T2_FRACTION ) && CORE::TInt8Fraction( 44, 1 ) == value.AsInt8Fraction() && CORE::TInt16Fraction( 300, 1 ) == value.AsInt16Fraction() );
        ASSERT_TRUE( value.Set( lost, 16, GUCEF_DATATYPE_INT64T2_FRACTION ) && CORE::TInt8Fraction( 0, 1 ) == value.AsInt8Fraction() && CORE::TInt16Fraction( 1, 256 ) == value.AsInt16Fraction() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // VOID variants serialize and deserialize, they are used as stream segment end markers
    GUCEF_TESTFW_TESTCASE( "Test: VOID variant round trip" )
    try
    {
        CORE::CVariant voidVar;
        voidVar.SetVoidType();
        CORE::CVariant afterVoid( (Int32) 7 );

        CORE::CDynamicBuffer buffer( true );
        UInt32 bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( voidVar, 0, buffer, bytesWritten ) );
        UInt32 secondOffset = bytesWritten;
        bytesWritten = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Serialize( afterVoid, secondOffset, buffer, bytesWritten ) );

        CORE::CVariant var2;
        UInt32 bytesRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var2, 0, buffer, false, bytesRead ) );
        ASSERT_TRUE( var2.IsVoid() );
        ASSERT_TRUE( bytesRead == secondOffset );

        // the data after the VOID must be readable as well
        CORE::CVariant var3;
        bytesRead = 0;
        ASSERT_TRUE( CORE::CVariantBinarySerializer::Deserialize( var3, secondOffset, buffer, false, bytesRead ) );
        ASSERT_TRUE( var3.AsInt32() == 7 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL CVariantBinarySerializer TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
