/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDRNAllocationCounter.h"
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestDRNWire.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

static void
FillPattern( CORE::CDynamicBuffer& buffer, UInt32 size, UInt32 seed )
{
    buffer.SetDataSize( size );
    if ( 0 == size )
        return;
    UInt8* p = static_cast< UInt8* >( buffer.GetBufferPtr() );
    for ( UInt32 i=0; i<size; ++i )
        p[ i ] = (UInt8) ( i * 131 + seed * 7 + ( i >> 8 ) );
}

/*-------------------------------------------------------------------------*/

/** Writes a variant with the codec and reads it back, size gets the bytes it took */
static bool
CodecRoundTrip( const CORE::CVariant& value, CORE::CVariant& result, UInt32& size, const DRN::CDRNQuantisation* quantisation = GUCEF_NULL )
{
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    DRN::CDRNVariantCodec::Write( writer, value, quantisation );
    size = writer.GetOffset();
    DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), size );
    bool removed = true;
    return DRN::CDRNVariantCodec::Read( reader, result, &removed ) && !removed && 0 == reader.GetRemaining();
}

/*-------------------------------------------------------------------------*/

/**
 *  A second encoder of the wire format, written for clarity, with the data it expects a buffer to hold
 */
class CWireModel
{
    public:

    CWireModel( void ) : m_bytes(), m_offset( 0 ), m_random( 1 ) {}

    void Seed( UInt32 seed ) { m_random = seed; }

    UInt32 Random( void )
    {
        m_random ^= m_random << 13;
        m_random ^= m_random >> 17;
        m_random ^= m_random << 5;
        return m_random;
    }

    /** a value of a random bit width so that every varint length occurs */
    UInt64 RandomValue( void )
    {
        UInt64 high = Random();
        UInt64 value = ( high << 32 ) | Random();
        return value >> ( Random() % 64 );
    }

    UInt32 GetOffset( void ) const { return m_offset; }

    void SetOffset( UInt32 offset ) { m_offset = offset; }

    /** drops the data past the offset */
    void CutAtOffset( void ) { m_bytes.resize( m_offset ); }

    void Clear( void )
    {
        m_bytes.clear();
        m_offset = 0;
    }

    void Put( UInt8 byte )
    {
        if ( m_offset < (UInt32) m_bytes.size() )
            m_bytes[ m_offset ] = byte;
        else
            m_bytes.push_back( byte );
        ++m_offset;
    }

    void PutLittleEndian( UInt64 value, UInt32 size )
    {
        for ( UInt32 i=0; i<size; ++i )
            Put( (UInt8) ( value >> ( 8 * i ) ) );
    }

    void PutVar( UInt64 value )
    {
        do
        {
            UInt8 byte = (UInt8) ( value % 128 );
            value /= 128;
            Put( (UInt8) ( byte + ( value > 0 ? 128 : 0 ) ) );
        }
        while ( value > 0 );
    }

    void PutSigned( Int64 value )
    {
        PutVar( value >= 0 ? (UInt64) value * 2 : ( (UInt64) ( -( value + 1 ) ) ) * 2 + 1 );
    }

    void PutBytes( const UInt8* data, UInt32 size )
    {
        for ( UInt32 i=0; i<size; ++i )
            Put( data[ i ] );
    }

    static const UInt32 FieldTypeCount = 15;

    /** writes one field of the given type with a random value to both the writer and the model */
    void WriteField( DRN::CDRNWireWriter& writer, UInt32 type )
    {
        UInt64 value = RandomValue();
        UInt8 block[ 300 ];
        UInt32 size = 0 == Random() % 16 ? Random() % 300 : Random() % 12;
        for ( UInt32 i=0; i<size; ++i )
            block[ i ] = (UInt8) ( 'a' + Random() % 26 );

        switch ( type )
        {
            case 0: { writer.WriteUInt8( (UInt8) value ); PutLittleEndian( value, 1 ); break; }
            case 1: { writer.WriteUInt16( (UInt16) value ); PutLittleEndian( value, 2 ); break; }
            case 2: { writer.WriteUInt32( (UInt32) value ); PutLittleEndian( value, 4 ); break; }
            case 3: { writer.WriteUInt64( value ); PutLittleEndian( value, 8 ); break; }
            case 4:
            {
                Float32 f = (Float32) (Int64) value;
                UInt32 bits = 0;
                memcpy( &bits, &f, 4 );
                writer.WriteFloat32( f );
                PutLittleEndian( bits, 4 );
                break;
            }
            case 5:
            {
                Float64 f = (Float64) (Int64) value;
                UInt64 bits = 0;
                memcpy( &bits, &f, 8 );
                writer.WriteFloat64( f );
                PutLittleEndian( bits, 8 );
                break;
            }
            case 6: { writer.WriteBool( 0 != ( value & 1 ) ); Put( (UInt8) ( value & 1 ) ); break; }
            case 7: { writer.WriteVarUInt32( (UInt32) value ); PutVar( (UInt32) value ); break; }
            case 8: { writer.WriteVarUInt64( value ); PutVar( value ); break; }
            case 9: { writer.WriteVarInt32( (Int32) value ); PutSigned( (Int32) value ); break; }
            case 10: { writer.WriteVarInt64( (Int64) value ); PutSigned( (Int64) value ); break; }
            case 11: { writer.WriteBytes( block, size ); PutBytes( block, size ); break; }
            case 12: { writer.WriteSizedBytes( block, size ); PutVar( size ); PutBytes( block, size ); break; }
            case 13:
            {
                CORE::CString text( reinterpret_cast< const char* >( block ), size, size );
                writer.WriteString( text );
                PutVar( size );
                PutBytes( block, size );
                break;
            }
            default:
            {
                UInt8* room = writer.Reserve( size );
                if ( size > 0 )
                    memcpy( room, block, size );
                PutBytes( block, size );
                break;
            }
        }
    }

    /** whether the buffer and the writer report exactly what the model holds */
    bool Matches( const CORE::CDynamicBuffer& buffer, const DRN::CDRNWireWriter& writer ) const
    {
        UInt32 size = (UInt32) m_bytes.size();
        return writer.GetOffset() == m_offset &&
               buffer.GetDataSize() == size &&
               buffer.GetBufferSize() >= size &&
               ( 0 == size || 0 == memcmp( buffer.GetConstBufferPtr(), &m_bytes[ 0 ], size ) );
    }

    private:

    GUCEF::vector< UInt8 > m_bytes;
    UInt32 m_offset;
    UInt32 m_random;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNWireTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Wire" );

    GUCEF_TESTFW_TESTCASE( "Wire: Varints round trip at every byte length boundary, signed values zig-zag" )
    try
    {
        const UInt64 values[] = { 0, 1, 127, 128, 255, 16383, 16384, 2097151, 2097152, 268435455, 268435456,
                                  0xFFFFFFFFULL, 0x100000000ULL, 0x7FFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL };
        const UInt32 expectedSizes[] = { 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 5, 9, 10 };
        const UInt32 count = sizeof( values ) / sizeof( values[ 0 ] );

        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        for ( UInt32 i=0; i<count; ++i )
        {
            UInt32 before = writer.GetOffset();
            writer.WriteVarUInt64( values[ i ] );
            ASSERT_TRUE( expectedSizes[ i ] == writer.GetOffset() - before );
            ASSERT_TRUE( expectedSizes[ i ] == DRN::CDRNWireWriter::GetVarUInt64Size( values[ i ] ) );
        }
        const Int64 signedValues[] = { 0, -1, 1, -64, 64, -65, 2147483647LL, -2147483647LL - 1, 0x7FFFFFFFFFFFFFFFLL, -0x7FFFFFFFFFFFFFFFLL - 1 };
        const UInt32 signedCount = sizeof( signedValues ) / sizeof( signedValues[ 0 ] );
        for ( UInt32 i=0; i<signedCount; ++i )
            writer.WriteVarInt64( signedValues[ i ] );
        writer.WriteVarInt32( -1 );
        writer.WriteVarUInt32( 0xFFFFFFFF );
        ASSERT_TRUE( buffer.GetDataSize() == writer.GetOffset() );

        DRN::CDRNWireReader reader( buffer );
        for ( UInt32 i=0; i<count; ++i )
        {
            UInt64 value = 1;
            ASSERT_TRUE( reader.ReadVarUInt64( value ) );
            ASSERT_TRUE( values[ i ] == value );
        }
        for ( UInt32 i=0; i<signedCount; ++i )
        {
            Int64 value = 1;
            ASSERT_TRUE( reader.ReadVarInt64( value ) );
            ASSERT_TRUE( signedValues[ i ] == value );
        }
        Int32 minusOne = 0;
        UInt32 maxUInt32 = 0;
        ASSERT_TRUE( reader.ReadVarInt32( minusOne ) && -1 == minusOne );
        ASSERT_TRUE( reader.ReadVarUInt32( maxUInt32 ) && 0xFFFFFFFF == maxUInt32 );
        ASSERT_TRUE( 0 == reader.GetRemaining() );
        ASSERT_FALSE( reader.HasFailed() );

        // small zig-zag values stay small
        ASSERT_TRUE( 1 == DRN::CDRNWireWriter::ZigZagEncode32( -1 ) && 2 == DRN::CDRNWireWriter::ZigZagEncode32( 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: Fixed size integers are little endian, floats, strings and byte blocks round trip" )
    try
    {
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        writer.WriteUInt8( 0xAB );
        writer.WriteUInt16( 0x1234 );
        writer.WriteUInt32( 0x89ABCDEF );
        writer.WriteUInt64( 0x0102030405060708ULL );
        writer.WriteFloat32( 1.5f );
        writer.WriteFloat64( -2.25 );
        writer.WriteBool( true );
        writer.WriteString( "h\xC3\xA9llo" );
        writer.WriteString( CORE::CString::Empty );
        const UInt8 blob[] = { 0, 1, 2, 0xFF };
        writer.WriteSizedBytes( blob, sizeof( blob ) );

        const UInt8* raw = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );
        ASSERT_TRUE( 0xAB == raw[ 0 ] && 0x34 == raw[ 1 ] && 0x12 == raw[ 2 ] );
        ASSERT_TRUE( 0xEF == raw[ 3 ] && 0x89 == raw[ 6 ] );
        ASSERT_TRUE( 0x08 == raw[ 7 ] && 0x01 == raw[ 14 ] );

        DRN::CDRNWireReader reader( buffer );
        UInt8 u8 = 0; UInt16 u16 = 0; UInt32 u32 = 0; UInt64 u64 = 0; Float32 f32 = 0; Float64 f64 = 0; bool b = false;
        CORE::CString text, empty( "x" );
        const UInt8* blobView = GUCEF_NULL;
        UInt32 blobSize = 0;
        ASSERT_TRUE( reader.ReadUInt8( u8 ) && 0xAB == u8 );
        ASSERT_TRUE( reader.ReadUInt16( u16 ) && 0x1234 == u16 );
        ASSERT_TRUE( reader.ReadUInt32( u32 ) && 0x89ABCDEF == u32 );
        ASSERT_TRUE( reader.ReadUInt64( u64 ) && 0x0102030405060708ULL == u64 );
        ASSERT_TRUE( reader.ReadFloat32( f32 ) && 1.5f == f32 );
        ASSERT_TRUE( reader.ReadFloat64( f64 ) && -2.25 == f64 );
        ASSERT_TRUE( reader.ReadBool( b ) && b );
        ASSERT_TRUE( reader.ReadString( text ) && text == "h\xC3\xA9llo" );
        ASSERT_TRUE( reader.ReadString( empty ) && empty.IsNULLOrEmpty() );
        ASSERT_TRUE( reader.ReadSizedBytes( blobView, blobSize ) && sizeof( blob ) == blobSize && 0 == memcmp( blob, blobView, blobSize ) );
        ASSERT_TRUE( 0 == reader.GetRemaining() );

        // reading past the end fails and keeps failing
        ASSERT_FALSE( reader.ReadUInt8( u8 ) );
        ASSERT_TRUE( reader.HasFailed() );
        UInt32 dummy = 0;
        ASSERT_FALSE( reader.ReadVarUInt32( dummy ) );

        // a truncated varint fails, a sized block longer than the data fails
        const UInt8 truncated[] = { 0x80, 0x80 };
        DRN::CDRNWireReader truncatedReader( truncated, sizeof( truncated ) );
        ASSERT_FALSE( truncatedReader.ReadVarUInt32( dummy ) );
        const UInt8 tooLong[] = { 0x05, 0x01, 0x02 };
        DRN::CDRNWireReader tooLongReader( tooLong, sizeof( tooLong ) );
        ASSERT_FALSE( tooLongReader.ReadSizedBytes( blobView, blobSize ) );
        // more than 32 bits for a 32 bit varint fails
        const UInt8 wide[] = { 0x80, 0x80, 0x80, 0x80, 0x10 };
        DRN::CDRNWireReader wideReader( wide, sizeof( wide ) );
        ASSERT_FALSE( wideReader.ReadVarUInt32( dummy ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: The writer does not allocate once its buffer is large enough" )
    try
    {
        CORE::CDynamicBuffer buffer;
        buffer.SetBufferSize( 4096, false );
        const void* before = buffer.GetConstBufferPtr();
        for ( UInt32 round=0; round<100; ++round )
        {
            DRN::CDRNWireWriter writer( buffer );
            for ( UInt32 i=0; i<200; ++i )
                writer.WriteVarUInt32( i * 1000 );
            ASSERT_TRUE( buffer.GetConstBufferPtr() == before );
            buffer.SetDataSize( 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: Variants round trip through the codec with their type, numbers compact and quantised when asked, without allocating" )
    try
    {
        // every type comes back as itself
        CORE::CVariant values[ 15 ];
        values[ 0 ] = CORE::CVariant( (UInt8) 200 );
        values[ 1 ] = CORE::CVariant( (UInt16) 60000 );
        values[ 2 ] = CORE::CVariant( (UInt32) 4000000000u );
        values[ 3 ] = CORE::CVariant( (UInt64) 1000000000000000000ull );
        values[ 4 ] = CORE::CVariant( (Int8) -100 );
        values[ 5 ] = CORE::CVariant( (Int16) -30000 );
        values[ 6 ] = CORE::CVariant( (Int32) -2000000000 );
        values[ 7 ] = CORE::CVariant( (Int64) -9000000000000000000ll );
        values[ 8 ] = CORE::CVariant( (Float32) 3.25f );
        values[ 9 ] = CORE::CVariant( (Float64) -1.0e100 );
        values[ 10 ] = CORE::CVariant( true );
        values[ 11 ] = CORE::CVariant( "plain text" );
        values[ 12 ] = CORE::CVariant( CORE::CString( "utf8 text" ) );
        const UInt8 blob[ 5 ] = { 0, 1, 2, 254, 255 };
        values[ 13 ].Set( blob, sizeof( blob ), GUCEF_DATATYPE_BINARY_BLOB );
        // values[ 14 ] stays an empty variant
        for ( UInt32 i=0; i<15; ++i )
        {
            CORE::CVariant result;
            UInt32 size = 0;
            ASSERT_TRUE( CodecRoundTrip( values[ i ], result, size ) );
            ASSERT_TRUE( result.GetTypeId() == values[ i ].GetTypeId() );
            ASSERT_TRUE( DRN::CDRNVariantCodec::IsSame( values[ i ], result ) );
        }

        // small numbers are small: a tag and a varint
        CORE::CVariant result;
        UInt32 size = 0;
        ASSERT_TRUE( CodecRoundTrip( CORE::CVariant( (UInt32) 5 ), result, size ) && 2 == size );
        ASSERT_TRUE( CodecRoundTrip( CORE::CVariant( (Int32) -1 ), result, size ) && 2 == size && -1 == result.AsInt32() );

        // quantised floats: the decimal places that were asked for, fewer bytes
        DRN::CDRNQuantisation twoDecimals( 2, 0 );
        ASSERT_TRUE( CodecRoundTrip( CORE::CVariant( (Float32) 12.3456f ), result, size, &twoDecimals ) );
        ASSERT_TRUE( GUCEF_DATATYPE_FLOAT32 == result.GetTypeId() && result.AsFloat32() > 12.349f && result.AsFloat32() < 12.351f && size <= 4 );
        CORE::CVariant quantised( (Float32) 12.3456f );
        DRN::CDRNVariantCodec::Quantise( quantised, twoDecimals );
        ASSERT_TRUE( DRN::CDRNVariantCodec::IsSame( quantised, result ) );
        ASSERT_TRUE( CodecRoundTrip( CORE::CVariant( (Float64) -7.000049 ), result, size, &twoDecimals ) && -7.0 == result.AsFloat64() );

        // integers kept to a number of bits: unsigned masked, signed clamped
        DRN::CDRNQuantisation eightBits( -1, 8 );
        ASSERT_TRUE( CodecRoundTrip( CORE::CVariant( (UInt32) 0x1FF ), result, size, &eightBits ) && 0xFF == result.AsUInt32() );
        ASSERT_TRUE( CodecRoundTrip( CORE::CVariant( (Int32) 300 ), result, size, &eightBits ) && 127 == result.AsInt32() );
        ASSERT_TRUE( CodecRoundTrip( CORE::CVariant( (Int32) -300 ), result, size, &eightBits ) && -128 == result.AsInt32() );

        // the removal marker of a key
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        DRN::CDRNVariantCodec::WriteRemoved( writer );
        DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
        bool removed = false;
        ASSERT_TRUE( DRN::CDRNVariantCodec::Read( reader, result, &removed ) && removed );

        // different types are not the same, even with the same number
        ASSERT_FALSE( DRN::CDRNVariantCodec::IsSame( CORE::CVariant( (UInt32) 5 ), CORE::CVariant( (Int32) 5 ) ) );

        // numbers are written and read without allocating
        CORE::CDynamicBuffer hot;
        hot.SetBufferSize( 4096, false );
        CORE::CVariant hotValue( (Float32) 1.5f );
        CORE::CVariant hotResult( (Float32) 0 );
        DRNTEST::StartAllocationCounting();
        for ( UInt32 i=0; i<100; ++i )
        {
            hot.SetDataSize( 0 );
            DRN::CDRNWireWriter hotWriter( hot );
            DRN::CDRNVariantCodec::Write( hotWriter, hotValue, &twoDecimals );
            DRN::CDRNVariantCodec::Write( hotWriter, values[ 6 ] );
            DRN::CDRNWireReader hotReader( hot.GetConstBufferPtr(), hotWriter.GetOffset() );
            DRN::CDRNVariantCodec::Read( hotReader, hotResult );
            DRN::CDRNVariantCodec::Read( hotReader, hotResult );
        }
        UInt32 allocations = DRNTEST::StopAllocationCounting();
        if ( DRNTEST::IsAllocationCountingAvailable() )
            ASSERT_TRUE( 0 == allocations );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    // the round trips were still checked, only the allocation count could not be
    GUCEF_TESTFW_SKIP_IF( !DRNTEST::IsAllocationCountingAvailable(), DRNTEST::GetAllocationCountingUnavailableReason() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: the SHA-256 and HMAC-SHA256 of gucefCORE that DRN uses give the published test vectors (FIPS 180-4, RFC 4231)" )
    try
    {
        UInt8 digest[ 32 ];
        CORE::CSha256::Hash( "", 0, digest );
        ASSERT_TRUE( CORE::ConvertBytesToLowerHexString( digest, 32 ) == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855" );
        CORE::CSha256::Hash( "abc", 3, digest );
        ASSERT_TRUE( CORE::ConvertBytesToLowerHexString( digest, 32 ) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad" );
        const char* twoBlocks = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
        CORE::CSha256::Hash( twoBlocks, (UInt32) strlen( twoBlocks ), digest );
        ASSERT_TRUE( CORE::ConvertBytesToLowerHexString( digest, 32 ) == "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1" );

        // a million times 'a', fed in uneven pieces
        CORE::CSha256 sha;
        char chunk[ 997 ];
        memset( chunk, 'a', sizeof( chunk ) );
        UInt32 remaining = 1000000;
        while ( remaining > 0 )
        {
            UInt32 n = remaining < sizeof( chunk ) ? remaining : (UInt32) sizeof( chunk );
            sha.Update( chunk, n );
            remaining -= n;
        }
        sha.Final( digest );
        ASSERT_TRUE( CORE::ConvertBytesToLowerHexString( digest, 32 ) == "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0" );

        // RFC 4231 test case 1
        UInt8 key1[ 20 ];
        memset( key1, 0x0b, sizeof( key1 ) );
        CORE::CHmacSha256::Mac( key1, 20, "Hi There", 8, digest );
        ASSERT_TRUE( CORE::ConvertBytesToLowerHexString( digest, 32 ) == "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7" );
        // test case 2
        CORE::CHmacSha256::Mac( "Jefe", 4, "what do ya want for nothing?", 28, digest );
        ASSERT_TRUE( CORE::ConvertBytesToLowerHexString( digest, 32 ) == "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843" );
        // test case 3
        UInt8 key3[ 20 ];
        UInt8 data3[ 50 ];
        memset( key3, 0xaa, sizeof( key3 ) );
        memset( data3, 0xdd, sizeof( data3 ) );
        CORE::CHmacSha256::Mac( key3, 20, data3, 50, digest );
        ASSERT_TRUE( CORE::ConvertBytesToLowerHexString( digest, 32 ) == "773ea91e36800e46854db8ebd09181a72959098b3ef8c122d9635514ced565fe" );
        // test case 6: a key longer than the block size
        UInt8 key6[ 131 ];
        memset( key6, 0xaa, sizeof( key6 ) );
        const char* data6 = "Test Using Larger Than Block-Size Key - Hash Key First";
        CORE::CHmacSha256::Mac( key6, 131, data6, (UInt32) strlen( data6 ), digest );
        ASSERT_TRUE( CORE::ConvertBytesToLowerHexString( digest, 32 ) == "60e431591ee0b67f0d8a26aacbf5b77f8e0bc6213728c5140546040f0ee37f54" );

        UInt8 a[ 4 ] = { 1, 2, 3, 4 };
        UInt8 b[ 4 ] = { 1, 2, 3, 5 };
        ASSERT_TRUE( CORE::CSha256::ConstantTimeEquals( a, a, 4 ) );
        ASSERT_FALSE( CORE::CSha256::ConstantTimeEquals( a, b, 4 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: Endpoints parse and write their URI form, endpoint lists as string and data node" )
    try
    {
        DRN::CDRNEndpoint tcp( "tcp://example.org:4000" );
        ASSERT_TRUE( tcp.IsValid() );
        ASSERT_TRUE( tcp.GetChannelType() == "tcp" );
        ASSERT_TRUE( tcp.GetHost() == "example.org" && 4000 == tcp.GetPort() );
        ASSERT_TRUE( tcp.ToString() == "tcp://example.org:4000" );

        DRN::CDRNEndpoint ws( "ws://127.0.0.1:8080/game/lobby?region=eu&max=8" );
        ASSERT_TRUE( ws.GetChannelType() == DRN::CDRNEndpoint::ChannelTypeWebSocket );
        ASSERT_TRUE( ws.GetHost() == "127.0.0.1" && 8080 == ws.GetPort() );
        ASSERT_TRUE( ws.GetPath() == "/game/lobby" );
        ASSERT_TRUE( ws.GetParams().GetValueAlways( "region" ).AsString() == "eu" );
        ASSERT_TRUE( 8 == ws.GetParams().GetValueAlways( "max" ).AsUInt32() );
        DRN::CDRNEndpoint wsAgain( ws.ToString() );
        ASSERT_TRUE( wsAgain == ws );

        DRN::CDRNEndpoint relay( "relay://relay.example.org:7000/session1/42" );
        ASSERT_TRUE( relay.GetChannelType() == "relay" && relay.GetPath() == "/session1/42" );

        ASSERT_FALSE( DRN::CDRNEndpoint( "no scheme here" ).IsValid() );
        ASSERT_FALSE( DRN::CDRNEndpoint( "udp://" ).IsValid() );

        DRN::CDRNEndpointList list;
        ASSERT_TRUE( list.FromString( "udp://10.0.0.2:5000; tcp://203.0.113.9:5000 ;relay://relay:7000/s/3" ) );
        ASSERT_TRUE( 3 == list.GetCount() );
        ASSERT_TRUE( list.Get( 0 ).GetChannelType() == "udp" && list.Get( 2 ).GetChannelType() == "relay" );
        DRN::CDRNEndpointList fromString;
        fromString.FromString( list.ToString() );
        ASSERT_TRUE( fromString == list );

        CORE::CDataNode node( "Endpoints" );
        ASSERT_TRUE( list.SaveConfig( node ) );
        DRN::CDRNEndpointList fromNode;
        ASSERT_TRUE( fromNode.LoadConfig( node ) );
        ASSERT_TRUE( fromNode == list );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: A limit of bytes per second holds on average, lets whole messages through and does not save up more than its share" )
    try
    {
        // 30000 bytes per second at ticks of 5 ms, always more to send than allowed, in messages of up to 1200 bytes
        DRN::CDRNByteTokens tokens;
        UInt64 now = 5000000;
        UInt64 sent = 0;
        UInt32 smallest = GUCEF_UINT32MAX;
        for ( UInt32 tick=0; tick<2000; ++tick, now+=5000 )
        {
            UInt32 allowed = tokens.Refill( now, 30000, 1200 );
            while ( allowed > 0 )
            {
                UInt32 message = allowed < 1200 ? allowed : 1200;
                smallest = message < smallest ? message : smallest;
                tokens.Take( message );
                sent += message;
                allowed -= message;
                if ( allowed < 1200 )
                    break;
            }
        }
        // ten seconds, and what was saved up at the start: a tenth of a second
        ASSERT_TRUE( sent >= 300000 && sent <= 300000 + 3000 + 1200 );
        ASSERT_TRUE( 1200 == smallest );

        // a pause saves up a tenth of a second, a slower sender what it needs for one of its intervals
        now += 60000000;
        ASSERT_TRUE( 3000 == tokens.Refill( now, 30000, 1200 ) );
        ASSERT_TRUE( 6000 == DRN::CDRNByteTokens().Refill( now, 30000, 1200, 5 ) );

        // something large that was not held back is paid off within a tenth of a second
        tokens.Take( 1000000 );
        ASSERT_TRUE( 0 == tokens.Refill( now + 99000, 30000, 1200 ) );
        ASSERT_TRUE( 1200 == tokens.Refill( now + 101000, 30000, 1200 ) );

        // rates that do not come out in whole bytes per tick lose nothing
        DRN::CDRNByteTokens slow;
        now = 1000000;
        slow.Refill( now, 333, 100 );
        slow.Take( 200 );
        UInt32 ticks = 0;
        while ( 0 == slow.Refill( now, 333, 100 ) && ticks < 1000 )
        {
            now += 1000;
            ++ticks;
        }
        ASSERT_TRUE( ticks >= 300 && ticks <= 305 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: Node and session settings round trip through a data node" )
    try
    {
        DRN::CDRNNodeSettings settings;
        settings.m_serviceName = "game";
        settings.m_listenEndpoints.FromString( "udp://0.0.0.0:5000;ws://0.0.0.0:5001/drn" );
        ASSERT_TRUE( 2 == settings.m_ackDelayMs && 16 == settings.m_ackEveryPackets && 50 == settings.m_minRetransmitTimeoutMs );
        settings.m_echoIntervalMs = 77;
        settings.m_ackDelayMs = 3;
        settings.m_ackEveryPackets = 8;
        settings.m_minRetransmitTimeoutMs = 30;
        settings.m_ownThread = true;
        settings.m_firstSequence = 12345;
        settings.m_auth.authenticatorType = "shared-secret";
        settings.m_auth.SetSetting( "secret", "pw" );

        CORE::CDataNode node( "DRNNodeSettings" );
        ASSERT_TRUE( settings.SaveConfig( node ) );
        DRN::CDRNNodeSettings loaded;
        ASSERT_TRUE( loaded.LoadConfig( node ) );
        ASSERT_TRUE( loaded.m_nodeId == settings.m_nodeId && loaded.m_serviceName == "game" );
        ASSERT_TRUE( loaded.m_listenEndpoints == settings.m_listenEndpoints );
        ASSERT_TRUE( 77 == loaded.m_echoIntervalMs && loaded.m_ownThread && 12345 == loaded.m_firstSequence );
        ASSERT_TRUE( 3 == loaded.m_ackDelayMs && 8 == loaded.m_ackEveryPackets && 30 == loaded.m_minRetransmitTimeoutMs );
        DRN::CDRNNodeSettings copied( loaded );
        ASSERT_TRUE( 8 == copied.m_ackEveryPackets && 30 == copied.m_minRetransmitTimeoutMs );
        copied = DRN::CDRNNodeSettings();
        ASSERT_TRUE( 16 == copied.m_ackEveryPackets && 50 == copied.m_minRetransmitTimeoutMs );
        ASSERT_TRUE( loaded.m_auth.authenticatorType == "shared-secret" );
        ASSERT_FALSE( loaded.m_auth.CreateAuthenticator().IsNULL() );

        DRN::CDRNSessionSettings sessionSettings;
        sessionSettings.m_sessionName = "lobby";
        sessionSettings.m_topology = DRN::DRN_TOPOLOGY_PEER_TO_PEER;
        sessionSettings.m_maxMembers = 16;
        sessionSettings.m_maxBytesPerTickPerLink = 1500;
        sessionSettings.m_maxBytesPerSecondPerLink = 64000;
        CORE::CDataNode sessionNode( "DRNSessionSettings" );
        ASSERT_TRUE( sessionSettings.SaveConfig( sessionNode ) );
        DRN::CDRNSessionSettings loadedSession;
        ASSERT_TRUE( loadedSession.LoadConfig( sessionNode ) );
        ASSERT_TRUE( loadedSession.m_sessionName == "lobby" && DRN::DRN_TOPOLOGY_PEER_TO_PEER == loadedSession.m_topology && 16 == loadedSession.m_maxMembers );
        ASSERT_TRUE( 1500 == loadedSession.m_maxBytesPerTickPerLink && 64000 == loadedSession.m_maxBytesPerSecondPerLink );
        DRN::CDRNSessionSettings copiedSession( loadedSession );
        ASSERT_TRUE( 64000 == copiedSession.m_maxBytesPerSecondPerLink );
        copiedSession = DRN::CDRNSessionSettings();
        ASSERT_TRUE( 0 == copiedSession.m_maxBytesPerSecondPerLink );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: Stream framing gives the same packets for split, merged and byte by byte reads" )
    try
    {
        // a stream of frames of various sizes, including empty and multi-byte length prefixes
        const UInt32 sizes[] = { 0, 1, 2, 127, 128, 300, 16383, 16384, 70000, 5 };
        const UInt32 count = sizeof( sizes ) / sizeof( sizes[ 0 ] );
        CORE::CDynamicBuffer stream;
        GUCEF::vector< CORE::CDynamicBuffer > packets( count );
        UInt32 streamSize = 0;
        for ( UInt32 i=0; i<count; ++i )
        {
            FillPattern( packets[ i ], sizes[ i ], i );
            UInt8 header[ DRN::CDRNStreamFramer::MaxFrameHeaderSize ];
            UInt32 headerSize = DRN::CDRNStreamFramer::WriteFrameHeader( sizes[ i ], header );
            stream.Append( header, headerSize, true );
            if ( sizes[ i ] > 0 )
                stream.Append( packets[ i ].GetConstBufferPtr(), sizes[ i ], true );
            streamSize += headerSize + sizes[ i ];
        }
        ASSERT_TRUE( streamSize == stream.GetDataSize() );

        const UInt32 chunkSizes[] = { 1, 3, 7, 64, 1000, 65536, streamSize };
        for ( UInt32 c=0; c<sizeof( chunkSizes ) / sizeof( chunkSizes[ 0 ] ); ++c )
        {
            DRN::CDRNStreamFramer framer;
            UInt32 received = 0;
            bool allEqual = true;
            UInt32 offset = 0;
            while ( offset < streamSize )
            {
                UInt32 n = streamSize - offset < chunkSizes[ c ] ? streamSize - offset : chunkSizes[ c ];
                framer.BeginChunk( stream.GetConstBufferPtr( offset ), n );
                const UInt8* packet = GUCEF_NULL;
                UInt32 packetSize = 0;
                DRN::CDRNStreamFramer::TFrameResult result;
                while ( DRN::CDRNStreamFramer::FRAME_PACKET == ( result = framer.NextPacket( packet, packetSize ) ) )
                {
                    if ( received >= count || packetSize != sizes[ received ] ||
                         ( packetSize > 0 && 0 != memcmp( packet, packets[ received ].GetConstBufferPtr(), packetSize ) ) )
                        allEqual = false;
                    ++received;
                }
                ASSERT_TRUE( DRN::CDRNStreamFramer::FRAME_ERROR != result );
                framer.EndChunk();
                offset += n;
            }
            ASSERT_TRUE( allEqual );
            ASSERT_TRUE( count == received );
            ASSERT_TRUE( 0 == framer.GetPendingByteCount() );
        }

        // bad magic and a size over the limit are errors
        DRN::CDRNStreamFramer framer( 1024 );
        const UInt8 badMagic[] = { 0x47, 0x45, 0x01, 0x00 };
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        framer.BeginChunk( badMagic, sizeof( badMagic ) );
        ASSERT_TRUE( DRN::CDRNStreamFramer::FRAME_ERROR == framer.NextPacket( packet, packetSize ) );
        framer.Reset();
        UInt8 tooLarge[ DRN::CDRNStreamFramer::MaxFrameHeaderSize ];
        UInt32 tooLargeSize = DRN::CDRNStreamFramer::WriteFrameHeader( 2048, tooLarge );
        framer.BeginChunk( tooLarge, tooLargeSize );
        ASSERT_TRUE( DRN::CDRNStreamFramer::FRAME_ERROR == framer.NextPacket( packet, packetSize ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: Packet headers and messages round trip" )
    try
    {
        DRN::CDRNPacketHeader header;
        header.sequence = 0xFFFFFFFE;
        header.sendTime = 123456789012ULL;
        header.ackSequence = 77;
        header.ackBits = 0xA5A5A5A5;
        header.echoTime = 987654321ULL;
        header.echoHold = 1500;

        CORE::CDynamicBuffer packet;
        DRN::CDRNWireWriter writer( packet );
        DRN::CDRNPacketCodec::WriteHeader( writer, header );
        ASSERT_TRUE( writer.GetOffset() <= DRN::DRN_MAX_PACKET_HEADER_SIZE );
        const char* text = "payload";
        DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_APP, 300, DRN::DRN_LANE_RELIABLE_ORDERED, 70000, text, 7 );
        DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_DELTA, DRN::DRN_LANE_UNRELIABLE_SEQUENCED, 0, GUCEF_NULL, 0 );
        ASSERT_TRUE( DRN::CDRNPacketCodec::GetMessageSize( 300, DRN::DRN_LANE_RELIABLE_ORDERED, 70000, 7 ) + DRN::CDRNPacketCodec::GetMessageSize( DRN::DRN_REPL_GRID_DELTA, DRN::DRN_LANE_UNRELIABLE_SEQUENCED, 0, 0 )
                     == writer.GetOffset() - ( 1 + 5 + 6 + 1 + 4 + 5 + 2 ) );

        DRN::CDRNWireReader reader( packet );
        DRN::CDRNPacketHeader read;
        ASSERT_TRUE( DRN::CDRNPacketCodec::ReadHeader( reader, read ) );
        ASSERT_TRUE( read.sequence == header.sequence && read.sendTime == header.sendTime && read.ackSequence == header.ackSequence );
        ASSERT_TRUE( read.ackBits == header.ackBits && read.echoTime == header.echoTime && read.echoHold == header.echoHold );
        DRN::CDRNMessageView message;
        ASSERT_TRUE( DRN::CDRNPacketCodec::ReadMessage( reader, message ) );
        ASSERT_TRUE( DRN::DRN_MSGCLASS_APP == message.msgClass && 300 == message.opcode && 70000 == message.laneSequence );
        ASSERT_TRUE( 7 == message.payloadSize && 0 == memcmp( message.payload, text, 7 ) );
        ASSERT_TRUE( DRN::CDRNPacketCodec::ReadMessage( reader, message ) );
        ASSERT_TRUE( DRN::DRN_LANE_UNRELIABLE_SEQUENCED == message.lane && 0 == message.payloadSize );
        ASSERT_TRUE( 0 == reader.GetRemaining() );

        // a packet of another protocol is not read
        UInt8 other[] = { 0x47, 0x01, 0x02 };
        DRN::CDRNWireReader otherReader( other, sizeof( other ) );
        ASSERT_FALSE( DRN::CDRNPacketCodec::ReadHeader( otherReader, read ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: Sequence numbers compare wrap-safe and the receive window drops duplicates and stale ones" )
    try
    {
        ASSERT_TRUE( DRN::DRNIsNewerSequence( 1, 0xFFFFFFFF ) );
        ASSERT_TRUE( DRN::DRNIsNewerSequence( 5, 3 ) );
        ASSERT_FALSE( DRN::DRNIsNewerSequence( 0xFFFFFFF0, 2 ) );
        ASSERT_FALSE( DRN::DRNIsNewerSequence( 7, 7 ) );

        DRN::CDRNSequenceWindow window;
        UInt32 gap = 0;
        UInt32 sequence = 0xFFFFFFF0;
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_NEWEST == window.Accept( sequence, gap ) );
        for ( UInt32 i=0; i<40; ++i )
        {
            ++sequence;
            if ( 0 == sequence )
                continue;
            if ( 5 == i )
                continue;   // one lost on the way, before the wrap
            ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_NEWEST == window.Accept( sequence, gap ) );
        }
        ASSERT_TRUE( window.GetHighest() == sequence );
        // a duplicate, the late one, a stale one
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_DUPLICATE == window.Accept( sequence - 3, gap ) );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_LATE == window.Accept( 0xFFFFFFF0 + 6, gap ) );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_DUPLICATE == window.Accept( 0xFFFFFFF0 + 6, gap ) );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_TOO_OLD == window.Accept( sequence - 2000, gap ) );

        // gaps are reported, ack bits name the received ones
        DRN::CDRNSequenceWindow window2;
        window2.Accept( 10, gap );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_NEWEST == window2.Accept( 13, gap ) && 2 == gap );
        ASSERT_TRUE( 0x4 == ( window2.GetAckBits() & 0x7 ) );     // 12 and 11 missing, 10 received
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: Every field type gives the same bytes with every small amount of room left, in buffers with and without data" )
    try
    {
        CWireModel model;
        model.Seed( 0x5EED0001 );
        UInt32 failures = 0;
        for ( UInt32 type=0; type<CWireModel::FieldTypeCount; ++type )
        {
            for ( UInt32 room=0; room<=20; ++room )
            {
                for ( UInt32 repeat=0; repeat<8; ++repeat )
                {
                    // the buffer holds data up to where the writer starts, or up to its end
                    CORE::CDynamicBuffer buffer;
                    buffer.SetBufferSize( 64, false );
                    UInt32 held = 0 == ( repeat & 1 ) ? 64 - room : 64;
                    FillPattern( buffer, held, repeat );
                    model.Clear();
                    for ( UInt32 i=0; i<held; ++i )
                        model.Put( static_cast< const UInt8* >( buffer.GetConstBufferPtr() )[ i ] );
                    model.SetOffset( 64 - room );

                    DRN::CDRNWireWriter writer( buffer, 64 - room );
                    model.WriteField( writer, type );
                    failures += model.Matches( buffer, writer ) ? 0 : 1;
                    model.WriteField( writer, type );
                    failures += model.Matches( buffer, writer ) ? 0 : 1;
                }
            }
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: Long sequences of all field types match a second encoder, read between writes, with the writer and its buffer reused" )
    try
    {
        CWireModel model;
        model.Seed( 0x5EED0002 );
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        UInt32 failures = 0;
        for ( UInt32 message=0; message<200; ++message )
        {
            // the holder of the buffer starts a next message
            writer.SetOffset( 0 );
            buffer.SetDataSize( 0 );
            model.Clear();
            UInt32 fields = model.Random() % 200;
            for ( UInt32 i=0; i<fields; ++i )
            {
                model.WriteField( writer, model.Random() % CWireModel::FieldTypeCount );
                failures += model.Matches( buffer, writer ) ? 0 : 1;

                // going back over what was written, as for a count or for a field that did not fit
                if ( 0 == model.Random() % 20 )
                {
                    UInt32 offset = model.GetOffset() > 0 ? model.Random() % model.GetOffset() : 0;
                    writer.SetOffset( offset );
                    model.SetOffset( offset );
                }
            }
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wire: The writer follows what the holder of its buffer does between writes: shrink, release, swap, link, a second writer" )
    try
    {
        CWireModel model;
        model.Seed( 0x5EED0003 );
        CORE::CDynamicBuffer buffer;
        CORE::CDynamicBuffer other;
        CORE::CDynamicBuffer external;
        FillPattern( external, 100, 9 );
        CORE::CDynamicBuffer externalCopy( external );
        DRN::CDRNWireWriter writer( buffer );
        UInt32 failures = 0;
        for ( UInt32 round=0; round<600; ++round )
        {
            switch ( round % 6 )
            {
                case 0:     // the buffer is made smaller than the writer's position
                {
                    buffer.SetBufferSize( 0, true );
                    model.Clear();
                    writer.SetOffset( 0 );
                    break;
                }
                case 1:     // released and empty
                {
                    buffer.Clear( false );
                    model.Clear();
                    writer.SetOffset( 0 );
                    break;
                }
                case 2:     // another block of memory under the same buffer
                {
                    other.Clear( false );
                    other.CopyFrom( buffer.GetDataSize(), buffer.GetConstBufferPtr() );
                    buffer.Swap( other );
                    memset( other.GetBufferPtr(), 0, other.GetBufferSize() );
                    break;
                }
                case 3:     // linked to memory owned by someone else, which stays untouched
                {
                    buffer.LinkTo( external.GetConstBufferPtr(), external.GetDataSize() );
                    model.Clear();
                    model.PutBytes( static_cast< const UInt8* >( externalCopy.GetConstBufferPtr() ), 100 );
                    model.SetOffset( model.Random() % 101 );
                    writer.SetOffset( model.GetOffset() );
                    break;
                }
                case 4:     // another writer appends to the same buffer
                {
                    DRN::CDRNWireWriter second( buffer, buffer.GetDataSize() );
                    UInt32 offset = model.GetOffset();
                    model.SetOffset( buffer.GetDataSize() );
                    model.WriteField( second, 3 );
                    model.SetOffset( offset );
                    break;
                }
                default:    // the data size is cut back while the position stays
                {
                    buffer.SetDataSize( writer.GetOffset() );
                    model.CutAtOffset();
                    break;
                }
            }
            for ( UInt32 i=0; i<8; ++i )
            {
                model.WriteField( writer, model.Random() % CWireModel::FieldTypeCount );
                failures += model.Matches( buffer, writer ) ? 0 : 1;
            }
            failures += external == externalCopy ? 0 : 1;
        }
        ASSERT_TRUE( 0 == failures );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Variant codec: empty strings and non-native byte order round-trip" )
    try
    {
        CORE::CVariant emptyAscii;
        emptyAscii.Set( "", 0, GUCEF_DATATYPE_ASCII_STRING, false );
        CORE::CVariant emptyUtf8;
        emptyUtf8.Set( "", 0, GUCEF_DATATYPE_UTF8_STRING, false );
        CORE::CVariant out;
        UInt32 size = 0;
        ASSERT_TRUE( CodecRoundTrip( emptyAscii, out, size ) && GUCEF_DATATYPE_ASCII_STRING == out.GetTypeId() && 0 == out.ByteSize( false ) );
        ASSERT_TRUE( CodecRoundTrip( emptyUtf8, out, size ) && GUCEF_DATATYPE_UTF8_STRING == out.GetTypeId() && 0 == out.ByteSize( false ) );

        CORE::CVariant beInt32( (Int32) -123456 );
        beInt32.ToBigEndian();
        CORE::CVariant beUInt64( (UInt64) 0x0102030405060708ull );
        beUInt64.ToBigEndian();
        CORE::CVariant beFloat64( 3.141592653589793 );
        beFloat64.ToBigEndian();
        CORE::CVariant beInt32Copy( beInt32 );
        CORE::CVariant beUInt64Copy( beUInt64 );
        CORE::CVariant beFloat64Copy( beFloat64 );

        ASSERT_TRUE( DRN::CDRNVariantCodec::IsSame( beInt32, beInt32Copy ) );
        ASSERT_TRUE( DRN::CDRNVariantCodec::IsSame( beUInt64, beUInt64Copy ) );
        ASSERT_TRUE( DRN::CDRNVariantCodec::IsSame( beFloat64, beFloat64Copy ) );

        ASSERT_TRUE( CodecRoundTrip( beInt32, out, size ) && -123456 == out.AsInt32() );
        ASSERT_TRUE( CodecRoundTrip( beUInt64, out, size ) && 0x0102030405060708ull == out.AsUInt64() );
        ASSERT_TRUE( CodecRoundTrip( beFloat64, out, size ) && 3.141592653589793 == out.AsFloat64() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_BENCHMARK_TESTCASE( "Benchmark: CDRNWireWriter WriteString and CDRNVariantCodec Write/Read/IsSame" )
    try
    {
        static const UInt32 Rounds = 7;
        static const UInt32 StringIters = 50000;
        static const UInt32 MixIters = 20000;
        static const char* const Samples[] =
        {
            "",
            "hello",
            "gucefDRN/replication/entity/12345/transform",
            "UTF-8 payload: \xC3\xA9\xC3\xA0\xC3\xBC\xE2\x82\xAC"
        };
        static const UInt32 SampleCount = sizeof( Samples ) / sizeof( Samples[ 0 ] );

        CORE::CDynamicBuffer buffer;
        UInt64 stringUs[ Rounds ];
        UInt64 mixUs[ Rounds ];

        for ( UInt32 round = 0; round <= Rounds; ++round )
        {
            UInt64 start = DRN::CDRNClock::NowInMicroseconds();
            CORE::CString outStr;
            for ( UInt32 i = 0; i < StringIters; ++i )
            {
                DRN::CDRNWireWriter writer( buffer );
                const CORE::CString sample( Samples[ i % SampleCount ] );
                writer.WriteString( sample );
                DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
                if ( !reader.ReadString( outStr ) )
                    ERRORHERE;
            }
            UInt64 elapsed = DRN::CDRNClock::NowInMicroseconds() - start;
            if ( round > 0 )
                stringUs[ round - 1 ] = elapsed;
        }

        CORE::CVariant vAscii;
        vAscii.Set( "ascii-value-for-codec-bench", 27, GUCEF_DATATYPE_ASCII_STRING, false );
        CORE::CVariant vUtf8;
        vUtf8.Set( "utf8-value-\xC3\xA9\xC3\xA0\xE2\x82\xAC", 18, GUCEF_DATATYPE_UTF8_STRING, false );
        CORE::CVariant vEmptyAscii;
        vEmptyAscii.Set( "", 0, GUCEF_DATATYPE_ASCII_STRING, false );
        CORE::CVariant vEmptyUtf8;
        vEmptyUtf8.Set( "", 0, GUCEF_DATATYPE_UTF8_STRING, false );
        CORE::CVariant vUInt32( (UInt32) 0x12345678u );
        CORE::CVariant vBeInt64( (Int64) -9876543210123ll );
        vBeInt64.ToBigEndian();
        CORE::CVariant vBeFloat64( 42.125 );
        vBeFloat64.ToBigEndian();
        const UInt8 blobBytes[ 12 ] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
        CORE::CVariant vBlob;
        vBlob.Set( blobBytes, sizeof( blobBytes ), GUCEF_DATATYPE_BINARY_BLOB, false );
        CORE::CVariant vTs( CORE::CTimestamp::NowUTCTime() );

        const CORE::CVariant* mixItems[] = { &vAscii, &vUtf8, &vEmptyAscii, &vEmptyUtf8, &vUInt32, &vBeInt64, &vBeFloat64, &vBlob, &vTs };
        static const UInt32 MixCount = sizeof( mixItems ) / sizeof( mixItems[ 0 ] );

        for ( UInt32 round = 0; round <= Rounds; ++round )
        {
            UInt64 start = DRN::CDRNClock::NowInMicroseconds();
            CORE::CVariant decoded;
            for ( UInt32 i = 0; i < MixIters; ++i )
            {
                DRN::CDRNWireWriter writer( buffer );
                for ( UInt32 k = 0; k < MixCount; ++k )
                    DRN::CDRNVariantCodec::Write( writer, *mixItems[ k ] );
                DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
                for ( UInt32 k = 0; k < MixCount; ++k )
                {
                    if ( !DRN::CDRNVariantCodec::Read( reader, decoded ) )
                        ERRORHERE;
                    if ( !DRN::CDRNVariantCodec::IsSame( *mixItems[ k ], *mixItems[ k ] ) )
                        ERRORHERE;
                }
            }
            UInt64 elapsed = DRN::CDRNClock::NowInMicroseconds() - start;
            if ( round > 0 )
                mixUs[ round - 1 ] = elapsed;
        }

        for ( UInt32 a = 1; a < Rounds; ++a )
        {
            UInt64 ks = stringUs[ a ];
            UInt32 j = a;
            while ( j > 0 && stringUs[ j - 1 ] > ks ) { stringUs[ j ] = stringUs[ j - 1 ]; --j; }
            stringUs[ j ] = ks;

            UInt64 km = mixUs[ a ];
            j = a;
            while ( j > 0 && mixUs[ j - 1 ] > km ) { mixUs[ j ] = mixUs[ j - 1 ]; --j; }
            mixUs[ j ] = km;
        }

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRN BENCH wireWriteReadString median ms: " << ( (Float64) stringUs[ Rounds / 2 ] / 1000.0 ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRN BENCH variantCodecMix median ms: " << ( (Float64) mixUs[ Rounds / 2 ] / 1000.0 ) );
        ASSERT_TRUE( true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_PERF_TESTCASE( "Performance: nanoseconds per field written" )
    try
    {
        // the shape of a change message: a varint index, a type byte and a four byte value per entry
        static const UInt32 Entries = 1000;
        static const UInt32 Messages = 2000;
        static const UInt32 Rounds = 15;
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        UInt64 best = 0;
        for ( UInt32 round=0; round<=Rounds; ++round )
        {
            UInt64 start = DRN::CDRNClock::NowInMicroseconds();
            for ( UInt32 message=0; message<Messages; ++message )
            {
                writer.SetOffset( 0 );
                buffer.SetDataSize( 0 );
                for ( UInt32 i=0; i<Entries; ++i )
                {
                    writer.WriteVarUInt32( i );
                    writer.WriteUInt8( 6 );
                    writer.WriteUInt32( i + message );
                }
            }
            UInt64 elapsed = DRN::CDRNClock::NowInMicroseconds() - start;
            // the first round warms up
            if ( 1 == round || ( round > 1 && elapsed < best ) )
                best = elapsed;
        }
        Float64 perField = (Float64) best * 1000.0 / ( 3.0 * Entries * Messages );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Wire writer: " << perField << " ns per field, fastest of " << Rounds << " rounds" );
        ASSERT_TRUE( buffer.GetDataSize() == writer.GetOffset() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
