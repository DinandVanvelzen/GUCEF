/*
 *  gucefAUTH_TestApp: GUCEF test application for the authentication module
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_AUTH_CAUTHCRYPTO_H
#include "gucefAUTH_CAuthCrypto.h"
#define GUCEF_AUTH_CAUTHCRYPTO_H
#endif /* GUCEF_AUTH_CAUTHCRYPTO_H ? */

#ifndef GUCEF_AUTH_CSEALEDFILEWRITER_H
#include "gucefAUTH_CSealedFileWriter.h"
#define GUCEF_AUTH_CSEALEDFILEWRITER_H
#endif /* GUCEF_AUTH_CSEALEDFILEWRITER_H ? */

#ifndef GUCEF_AUTH_CSEALEDFILEREADER_H
#include "gucefAUTH_CSealedFileReader.h"
#define GUCEF_AUTH_CSEALEDFILEREADER_H
#endif /* GUCEF_AUTH_CSEALEDFILEREADER_H ? */

#include "TestFiles.h"
#include "TestAllocationCounter.h"
#include "TestSealedFile.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
  #include <sys/stat.h>
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t) do { if ( !(t) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw CORE::CString( "required: " #t ); } } while ( 0 )

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

typedef AUTH::CSealedFileFormat TFormat;

static const UInt32 SmallSegment = 64;

/*-------------------------------------------------------------------------*/

/** Deterministic test bytes: the same seed and offset always give the same byte */
static void
FillPattern( UInt8* target, UInt32 size, UInt64 offset, UInt32 seed )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<size; ++i )
    {
        UInt64 x = ( offset + i ) * 0x9E3779B97F4A7C15ULL + seed;
        x ^= x >> 29;
        x *= 0xBF58476D1CE4E5B9ULL;
        x ^= x >> 32;
        target[ i ] = (UInt8) ( x & 0xFF );
    }
}

/*-------------------------------------------------------------------------*/

static CORE::CDynamicBuffer
MakePlaintext( UInt32 size, UInt32 seed )
{GUCEF_TRACE;

    CORE::CDynamicBuffer plain;
    plain.SetBufferSize( size > 0 ? size : 1 );
    plain.SetDataSize( size );
    if ( size > 0 )
        FillPattern( static_cast< UInt8* >( plain.GetBufferPtr() ), size, 0, seed );
    return plain;
}

/*-------------------------------------------------------------------------*/

static void
MakeKey( UInt8* key, UInt8 fill )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TFormat::KeySize; ++i )
        key[ i ] = (UInt8) ( fill + i * 7 );
}

/*-------------------------------------------------------------------------*/

/** Seals 'plain' into memory, written in pieces of 'pieceSize' bytes (0: all at once, through WriteFrom()) */
static TFormat::EResult
SealToBuffer( const CORE::CDynamicBuffer& plain, const UInt8* key, const CORE::CString& context, UInt32 segmentSize, UInt32 pieceSize, CORE::CDynamicBuffer& sealed, UInt8* digest = GUCEF_NULL )
{GUCEF_TRACE;

    sealed.SetDataSize( 0 );
    CORE::CDynamicBufferAccess output( sealed );
    AUTH::CSealedFileWriter writer;
    TFormat::EResult result = writer.Begin( output, key, context.C_String(), context.Length(), segmentSize );
    if ( TFormat::RESULT_OK != result )
        return result;
    if ( 0 == pieceSize )
    {
        CORE::CDynamicBuffer copy( plain );
        CORE::CDynamicBufferAccess input( copy );
        UInt64 taken = 0;
        result = writer.WriteFrom( input, GUCEF_UINT64MAX, &taken );
        if ( TFormat::RESULT_OK == result && taken != plain.GetDataSize() )
            return TFormat::RESULT_IO_ERROR;
    }
    else
    {
        UInt32 done = 0;
        while ( TFormat::RESULT_OK == result && done < plain.GetDataSize() )
        {
            UInt32 count = plain.GetDataSize() - done < pieceSize ? plain.GetDataSize() - done : pieceSize;
            result = writer.Write( static_cast< const UInt8* >( plain.GetConstBufferPtr() ) + done, count );
            done += count;
        }
    }
    if ( TFormat::RESULT_OK != result )
        return result;
    result = writer.Finish();
    if ( TFormat::RESULT_OK == result && GUCEF_NULL != digest )
        writer.GetPlaintextDigest( digest );
    if ( TFormat::RESULT_OK == result && writer.GetSealedSize() != sealed.GetDataSize() )
        return TFormat::RESULT_IO_ERROR;
    return result;
}

/*-------------------------------------------------------------------------*/

/** Opens sealed bytes in memory into 'plain'; the result of Begin() or of UnsealTo() */
static TFormat::EResult
OpenBuffer( const CORE::CDynamicBuffer& sealed, const UInt8* key, CORE::CDynamicBuffer& plain, const CORE::CDynamicBuffer* expectedContext = GUCEF_NULL )
{GUCEF_TRACE;

    plain.SetDataSize( 0 );
    CORE::CDynamicBuffer copy( sealed );
    CORE::CDynamicBufferAccess input( copy );
    AUTH::CSealedFileReader reader;
    TFormat::EResult result = reader.Begin( input, key, expectedContext );
    if ( TFormat::RESULT_OK != result )
        return result;
    CORE::CDynamicBufferAccess output( plain );
    return reader.UnsealTo( output );
}

/*-------------------------------------------------------------------------*/

static bool
SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b )
{GUCEF_TRACE;

    return a.GetDataSize() == b.GetDataSize() && ( 0 == a.GetDataSize() || 0 == memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() ) );
}

/*-------------------------------------------------------------------------*/

/** Whether the bytes occur in the buffer */
static bool
ContainsBytes( const CORE::CDynamicBuffer& content, const void* bytes, UInt32 length )
{GUCEF_TRACE;

    const UInt8* data = static_cast< const UInt8* >( content.GetConstBufferPtr() );
    for ( UInt32 i=0; i+length<=content.GetDataSize(); ++i )
        if ( 0 == memcmp( data + i, bytes, length ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static CORE::CDynamicBuffer
ContextBytes( const char* text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    bytes.Append( text, (UInt32) strlen( text ) );
    return bytes;
}

/*-------------------------------------------------------------------------*/

/** Where a segment starts in a sealed file with the given context size */
static UInt32
SegmentOffset( UInt32 contextSize, UInt32 segmentSize, UInt32 index )
{GUCEF_TRACE;

    return TFormat::GetHeaderSize( contextSize ) + index * ( segmentSize + TFormat::TagSize );
}

/*-------------------------------------------------------------------------*/

/** A sink that keeps nothing but the SHA-256 and the count of what is written to it */
class CHashingSink : public CORE::CIOAccess
{
    public:

    CHashingSink( void ) : CORE::CIOAccess(), m_hash(), m_count( 0 ) {}
    virtual ~CHashingSink() {}
    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual UInt32 Read( void* /* dest */, UInt32 /* esize */, UInt32 /* elements */ ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual UInt32 Write( const void* srcdata, UInt32 esize, UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_hash.Update( srcdata, esize * elements );
        m_count += (UInt64) esize * elements;
        return elements;
    }
    virtual UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_count; }
    virtual Int32 Seek( Int64 /* offset */, Int32 /* origin */ ) GUCEF_VIRTUAL_OVERRIDE { return -1; }
    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool IsReadable( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual UInt64 GetSize( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_count; }
    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    void Final( UInt8* digest ) { m_hash.Final( digest ); }
    UInt64 GetCount( void ) const { return m_count; }

    private:

    CORE::CSha256 m_hash;
    UInt64 m_count;
};

/*-------------------------------------------------------------------------*/

/**
 *  An input that fails as a disk does: it gives its bytes up to 'failAt', then reads give nothing while Eof() stays false
 *  (fread() with the error flag set). 'failAt' at or past the size is a plain input that ends with Eof()
 */
class CFailingInput : public CORE::CIOAccess
{
    public:

    CFailingInput( const CORE::CDynamicBuffer& data, UInt32 failAt ) : CORE::CIOAccess(), m_data( data ), m_failAt( failAt ), m_position( 0 ) {}
    virtual ~CFailingInput() {}
    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual UInt32 Read( void* dest, UInt32 esize, UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE
    {
        const UInt32 limit = m_failAt < m_data.GetDataSize() ? m_failAt : m_data.GetDataSize();
        const UInt32 wanted = esize * elements;
        const UInt32 count = limit - m_position < wanted ? limit - m_position : wanted;
        if ( count > 0 )
            memcpy( dest, static_cast< const UInt8* >( m_data.GetConstBufferPtr() ) + m_position, count );
        m_position += count;
        return 0 == esize ? 0 : count / esize;
    }
    virtual UInt32 Write( const void* /* srcdata */, UInt32 /* esize */, UInt32 /* elements */ ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_position; }
    virtual Int32 Seek( Int64 /* offset */, Int32 /* origin */ ) GUCEF_VIRTUAL_OVERRIDE { return -1; }
    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_failAt >= m_data.GetDataSize() && m_position >= m_data.GetDataSize(); }
    virtual bool IsReadable( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual UInt64 GetSize( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_data.GetDataSize(); }
    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    private:

    CORE::CDynamicBuffer m_data;
    UInt32 m_failAt;
    UInt32 m_position;
};

/*-------------------------------------------------------------------------*/

/** Seals 'segments' whole segments plus one byte into 'sealed' (capacity given first) and returns the allocations it made */
static UInt32
CountSealAllocations( const CORE::CDynamicBuffer& plain, const UInt8* key, const CORE::CString& context, CORE::CDynamicBuffer& sealed, bool& ok )
{GUCEF_TRACE;

    sealed.SetDataSize( 0 );
    CORE::CDynamicBufferAccess output( sealed );
    AUTH::CSealedFileWriter writer;
    CORETEST::StartAllocationCounting();
    ok = TFormat::RESULT_OK == writer.Begin( output, key, context.C_String(), context.Length(), SmallSegment );
    const UInt8* bytes = static_cast< const UInt8* >( plain.GetConstBufferPtr() );
    for ( UInt32 done = 0; ok && done < plain.GetDataSize(); done += SmallSegment )
    {
        const UInt32 count = plain.GetDataSize() - done < SmallSegment ? plain.GetDataSize() - done : SmallSegment;
        ok = TFormat::RESULT_OK == writer.Write( bytes + done, count );
    }
    ok = ok && TFormat::RESULT_OK == writer.Finish();
    return CORETEST::StopAllocationCounting();
}

/*-------------------------------------------------------------------------*/

/** Opens 'sealed' into 'plain' (capacity given first) and returns the allocations it made */
static UInt32
CountOpenAllocations( const CORE::CDynamicBuffer& sealed, const UInt8* key, CORE::CDynamicBuffer& plain, bool& ok )
{GUCEF_TRACE;

    plain.SetDataSize( 0 );
    CORE::CDynamicBuffer copy( sealed );
    CORE::CDynamicBufferAccess input( copy );
    CORE::CDynamicBufferAccess output( plain );
    AUTH::CSealedFileReader reader;
    CORETEST::StartAllocationCounting();
    ok = TFormat::RESULT_OK == reader.Begin( input, key ) && TFormat::RESULT_OK == reader.UnsealTo( output );
    reader.End();
    return CORETEST::StopAllocationCounting();
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/** The peak resident set size of the process in KiB (VmHWM), 0 when it cannot be read */
static UInt64
ReadPeakRssKiB( void )
{GUCEF_TRACE;

    FILE* status = fopen( "/proc/self/status", "r" );
    if ( GUCEF_NULL == status )
        return 0;
    char line[ 256 ];
    UInt64 value = 0;
    while ( GUCEF_NULL != fgets( line, sizeof( line ), status ) )
    {
        if ( 0 == strncmp( line, "VmHWM:", 6 ) )
        {
            value = (UInt64) strtoull( line + 6, GUCEF_NULL, 10 );
            break;
        }
    }
    fclose( status );
    return value;
}

/*-------------------------------------------------------------------------*/

/** Starts a new peak resident set size measurement; false when the kernel does not allow it */
static bool
ResetPeakRss( void )
{GUCEF_TRACE;

    FILE* refs = fopen( "/proc/self/clear_refs", "w" );
    if ( GUCEF_NULL == refs )
        return false;
    bool ok = 1 == fwrite( "5", 1, 1, refs );
    ok = 0 == fclose( refs ) && ok;
    return ok;
}

#endif

/*-------------------------------------------------------------------------*/

void
PerformSealedFileTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING sealed file TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "SealedFile" );

    UInt8 key[ TFormat::KeySize ];
    UInt8 otherKey[ TFormat::KeySize ];
    MakeKey( key, 11 );
    MakeKey( otherKey, 12 );
    const CORE::CString context = "VS.TEST.Sealed/0123456789abcdef";

    GUCEF_TESTFW_TESTCASE( "Test: A key wrapped under a key encryption key opens with that key and the same associated data only" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            UInt8 documentKey[ 32 ];
            MakeKey( documentKey, 99 );
            const char aad[] = "item/one";
            CORE::CDynamicBuffer wrapped;
            REQUIRE_TRUE( AUTH::CAuthCrypto::WrapKey( key, aad, sizeof( aad ) - 1, documentKey, 32, wrapped ) );
            ASSERT_TRUE( AUTH::CAuthCrypto::WrappedKeySize == wrapped.GetDataSize() );
            ASSERT_FALSE( ContainsBytes( wrapped, documentKey, 8 ) );

            UInt8 opened[ 32 ];
            ASSERT_TRUE( AUTH::CAuthCrypto::UnwrapKey( key, aad, sizeof( aad ) - 1, wrapped.GetConstBufferPtr(), wrapped.GetDataSize(), opened, 32 ) );
            ASSERT_TRUE( 0 == memcmp( opened, documentKey, 32 ) );

            // another key encryption key, other associated data, a changed byte, a wrong size
            UInt8 zero[ 32 ];
            memset( zero, 0, sizeof( zero ) );
            ASSERT_FALSE( AUTH::CAuthCrypto::UnwrapKey( otherKey, aad, sizeof( aad ) - 1, wrapped.GetConstBufferPtr(), wrapped.GetDataSize(), opened, 32 ) );
            ASSERT_TRUE( 0 == memcmp( opened, zero, 32 ) );
            const char otherAad[] = "item/two";
            ASSERT_FALSE( AUTH::CAuthCrypto::UnwrapKey( key, otherAad, sizeof( otherAad ) - 1, wrapped.GetConstBufferPtr(), wrapped.GetDataSize(), opened, 32 ) );
            for ( UInt32 i=0; i<wrapped.GetDataSize(); ++i )
            {
                CORE::CDynamicBuffer changed( wrapped );
                static_cast< UInt8* >( changed.GetBufferPtr() )[ i ] ^= 0x01;
                ASSERT_FALSE( AUTH::CAuthCrypto::UnwrapKey( key, aad, sizeof( aad ) - 1, changed.GetConstBufferPtr(), changed.GetDataSize(), opened, 32 ) );
            }
            ASSERT_FALSE( AUTH::CAuthCrypto::UnwrapKey( key, aad, sizeof( aad ) - 1, wrapped.GetConstBufferPtr(), wrapped.GetDataSize() - 1, opened, 32 ) );

            // a fresh nonce per wrap
            CORE::CDynamicBuffer again;
            REQUIRE_TRUE( AUTH::CAuthCrypto::WrapKey( key, aad, sizeof( aad ) - 1, documentKey, 32, again ) );
            ASSERT_FALSE( SameBytes( wrapped, again ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Sealed files of 0, 1, segment - 1, segment, segment + 1 and 3 segments + 1 bytes open to the same bytes" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            const UInt32 sizes[] = { 0, 1, SmallSegment - 1, SmallSegment, SmallSegment + 1, 3 * SmallSegment + 1 };
            const UInt32 pieces[] = { 0, 1, 7, SmallSegment, 1000 };
            for ( UInt32 s=0; s<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++s )
            {
                for ( UInt32 p=0; p<sizeof( pieces ) / sizeof( pieces[ 0 ] ); ++p )
                {
                    CORE::CDynamicBuffer plain = MakePlaintext( sizes[ s ], 5 + s );
                    CORE::CDynamicBuffer sealed;
                    UInt8 digest[ 32 ];
                    REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, pieces[ p ], sealed, digest ) );
                    ASSERT_TRUE( sealed.GetDataSize() == TFormat::GetSealedSize( sizes[ s ], SmallSegment, context.Length() ) );
                    UInt8 expected[ 32 ];
                    CORE::CSha256::Hash( plain.GetConstBufferPtr(), plain.GetDataSize(), expected );
                    ASSERT_TRUE( 0 == memcmp( digest, expected, 32 ) );

                    CORE::CDynamicBuffer opened;
                    ASSERT_TRUE( TFormat::RESULT_OK == OpenBuffer( sealed, key, opened ) );
                    ASSERT_TRUE( SameBytes( plain, opened ) );
                    if ( sizes[ s ] >= 16 )
                    {
                        // no plaintext in the sealed bytes
                        ASSERT_FALSE( ContainsBytes( sealed, plain.GetConstBufferPtr(), 16 ) );
                    }
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The reader gives the context, the digest and the plaintext as a sequential CIOAccess" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            CORE::CDynamicBuffer plain = MakePlaintext( 3 * SmallSegment + 1, 3 );
            CORE::CDynamicBuffer sealed;
            REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, sealed ) );
            CORE::CDynamicBufferAccess input( sealed );
            AUTH::CSealedFileReader reader;
            REQUIRE_TRUE( TFormat::RESULT_OK == reader.Begin( input, key ) );
            ASSERT_TRUE( SameBytes( reader.GetContext(), ContextBytes( context.C_String() ) ) );
            ASSERT_TRUE( SmallSegment == reader.GetSegmentSize() );
            ASSERT_TRUE( plain.GetDataSize() == reader.GetSize() );
            ASSERT_TRUE( 0 == reader.Tell() );
            ASSERT_FALSE( reader.Eof() );
            ASSERT_FALSE( reader.IsWriteable() );
            ASSERT_TRUE( 0 == reader.Write( "x", 1, 1 ) );
            ASSERT_TRUE( GUCEF_NULL == reader.Clone() );

            CORE::CDynamicBuffer collected;
            UInt8 block[ 37 ];
            while ( !reader.Eof() )
            {
                UInt32 count = reader.Read( block, 1, sizeof( block ) );
                if ( 0 == count )
                    break;
                collected.Append( block, count );
                ASSERT_TRUE( collected.GetDataSize() == reader.Tell() );
            }
            ASSERT_TRUE( reader.IsComplete() );
            ASSERT_TRUE( TFormat::RESULT_OK == reader.GetResult() );
            ASSERT_TRUE( SameBytes( plain, collected ) );
            ASSERT_TRUE( 0 == reader.Seek( 0, SEEK_CUR ) );
            ASSERT_TRUE( 0 != reader.Seek( 0, SEEK_SET ) );
            ASSERT_TRUE( reader.GetPlaintextDigestHex() == AUTH::CAuthCrypto::Sha256Hex( plain.GetConstBufferPtr(), plain.GetDataSize() ) );
            reader.End();
            ASSERT_FALSE( reader.IsValid() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A wrong key and an unexpected context are refused before any plaintext" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            CORE::CDynamicBuffer plain = MakePlaintext( 2 * SmallSegment, 4 );
            CORE::CDynamicBuffer sealed;
            REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, sealed ) );
            CORE::CDynamicBuffer opened;
            ASSERT_TRUE( TFormat::RESULT_WRONG_KEY == OpenBuffer( sealed, otherKey, opened ) );
            ASSERT_TRUE( 0 == opened.GetDataSize() );
            CORE::CDynamicBuffer expected = ContextBytes( context.C_String() );
            ASSERT_TRUE( TFormat::RESULT_OK == OpenBuffer( sealed, key, opened, &expected ) );
            CORE::CDynamicBuffer other = ContextBytes( "VS.TEST.Sealed/0123456789abcdee" );
            ASSERT_TRUE( TFormat::RESULT_CONTEXT_MISMATCH == OpenBuffer( sealed, key, opened, &other ) );
            CORE::CDynamicBuffer shorter = ContextBytes( "VS.TEST.Sealed" );
            ASSERT_TRUE( TFormat::RESULT_CONTEXT_MISMATCH == OpenBuffer( sealed, key, opened, &shorter ) );
            ASSERT_TRUE( 0 == opened.GetDataSize() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A changed byte anywhere in a sealed file makes it fail" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            CORE::CDynamicBuffer plain = MakePlaintext( 3 * SmallSegment + 1, 6 );
            CORE::CDynamicBuffer sealed;
            REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, sealed ) );
            UInt32 accepted = 0;
            UInt32 segmentDamage = 0;
            const UInt32 firstSegment = SegmentOffset( context.Length(), SmallSegment, 0 );
            for ( UInt32 i=0; i<sealed.GetDataSize(); ++i )
            {
                CORE::CDynamicBuffer changed( sealed );
                static_cast< UInt8* >( changed.GetBufferPtr() )[ i ] ^= 0x80;
                CORE::CDynamicBuffer opened;
                TFormat::EResult result = OpenBuffer( changed, key, opened );
                if ( TFormat::RESULT_OK == result )
                    ++accepted;
                if ( i >= firstSegment && TFormat::RESULT_SEGMENT_DAMAGED == result )
                    ++segmentDamage;
            }
            ASSERT_TRUE( 0 == accepted );
            ASSERT_TRUE( sealed.GetDataSize() - firstSegment == segmentDamage );

            // the header: a changed segment size or context is a damaged header, not a wrong key
            CORE::CDynamicBuffer changedSize( sealed );
            static_cast< UInt8* >( changedSize.GetBufferPtr() )[ 12 ] ^= 0x01;
            CORE::CDynamicBuffer opened;
            ASSERT_TRUE( TFormat::RESULT_HEADER_DAMAGED == OpenBuffer( changedSize, key, opened ) );
            CORE::CDynamicBuffer changedContext( sealed );
            static_cast< UInt8* >( changedContext.GetBufferPtr() )[ TFormat::FixedHeaderSize ] ^= 0x01;
            ASSERT_TRUE( TFormat::RESULT_HEADER_DAMAGED == OpenBuffer( changedContext, key, opened ) );
            CORE::CDynamicBuffer changedMagic( sealed );
            static_cast< UInt8* >( changedMagic.GetBufferPtr() )[ 0 ] ^= 0x01;
            ASSERT_TRUE( TFormat::RESULT_NOT_SEALED_FILE == OpenBuffer( changedMagic, key, opened ) );
            CORE::CDynamicBuffer changedVersion( sealed );
            static_cast< UInt8* >( changedVersion.GetBufferPtr() )[ 8 ] = 2;
            ASSERT_TRUE( TFormat::RESULT_UNSUPPORTED_VERSION == OpenBuffer( changedVersion, key, opened ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A sealed file cut short at any length, or with a byte added, fails" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            const UInt32 sizes[] = { 0, 2 * SmallSegment, 3 * SmallSegment + 1 };
            for ( UInt32 s=0; s<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++s )
            {
                CORE::CDynamicBuffer plain = MakePlaintext( sizes[ s ], 7 );
                CORE::CDynamicBuffer sealed;
                REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, sealed ) );
                UInt32 accepted = 0;
                for ( UInt32 length=0; length<sealed.GetDataSize(); ++length )
                {
                    CORE::CDynamicBuffer cut;
                    if ( length > 0 )
                        cut.Append( sealed.GetConstBufferPtr(), length );
                    CORE::CDynamicBuffer opened;
                    if ( TFormat::RESULT_OK == OpenBuffer( cut, key, opened ) )
                        ++accepted;
                }
                ASSERT_TRUE( 0 == accepted );

                CORE::CDynamicBuffer longer( sealed );
                UInt8 extra = 0;
                longer.Append( &extra, 1 );
                CORE::CDynamicBuffer opened;
                ASSERT_TRUE( TFormat::RESULT_OK != OpenBuffer( longer, key, opened ) );
                CORE::CDynamicBuffer withTag( sealed );
                withTag.Append( static_cast< const UInt8* >( sealed.GetConstBufferPtr() ) + sealed.GetDataSize() - TFormat::TagSize, TFormat::TagSize );
                ASSERT_TRUE( TFormat::RESULT_OK != OpenBuffer( withTag, key, opened ) );
            }

            // cut at a segment boundary: the segment before becomes the last one, its final flag gives it away
            CORE::CDynamicBuffer plain = MakePlaintext( 3 * SmallSegment, 8 );
            CORE::CDynamicBuffer sealed;
            REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, sealed ) );
            CORE::CDynamicBuffer cut;
            cut.Append( sealed.GetConstBufferPtr(), SegmentOffset( context.Length(), SmallSegment, 2 ) );
            CORE::CDynamicBuffer opened;
            ASSERT_TRUE( TFormat::RESULT_SEGMENT_DAMAGED == OpenBuffer( cut, key, opened ) );
            // what was handed out before the failure is the authentic prefix only
            ASSERT_TRUE( SmallSegment == opened.GetDataSize() );
            ASSERT_TRUE( 0 == memcmp( opened.GetConstBufferPtr(), plain.GetConstBufferPtr(), SmallSegment ) );
            CORE::CDynamicBuffer headerOnly;
            headerOnly.Append( sealed.GetConstBufferPtr(), TFormat::GetHeaderSize( context.Length() ) );
            ASSERT_TRUE( TFormat::RESULT_TRUNCATED == OpenBuffer( headerOnly, key, opened ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Segments in another order, or taken from another file under the same key, fail" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            CORE::CDynamicBuffer plain = MakePlaintext( 3 * SmallSegment + 1, 9 );
            CORE::CDynamicBuffer sealed;
            REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, sealed ) );
            const UInt32 chunk = SmallSegment + TFormat::TagSize;
            const UInt32 first = SegmentOffset( context.Length(), SmallSegment, 0 );
            const UInt32 second = SegmentOffset( context.Length(), SmallSegment, 1 );

            CORE::CDynamicBuffer swapped( sealed );
            UInt8* bytes = static_cast< UInt8* >( swapped.GetBufferPtr() );
            memcpy( bytes + first, static_cast< const UInt8* >( sealed.GetConstBufferPtr() ) + second, chunk );
            memcpy( bytes + second, static_cast< const UInt8* >( sealed.GetConstBufferPtr() ) + first, chunk );
            CORE::CDynamicBuffer opened;
            ASSERT_TRUE( TFormat::RESULT_SEGMENT_DAMAGED == OpenBuffer( swapped, key, opened ) );
            ASSERT_TRUE( 0 == opened.GetDataSize() );

            // the same plaintext, key and context sealed again: a segment of one does not fit the other
            CORE::CDynamicBuffer again;
            REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, again ) );
            ASSERT_FALSE( SameBytes( sealed, again ) );
            CORE::CDynamicBuffer spliced( sealed );
            memcpy( static_cast< UInt8* >( spliced.GetBufferPtr() ) + second, static_cast< const UInt8* >( again.GetConstBufferPtr() ) + second, chunk );
            ASSERT_TRUE( TFormat::RESULT_SEGMENT_DAMAGED == OpenBuffer( spliced, key, opened ) );
            ASSERT_TRUE( SmallSegment == opened.GetDataSize() );
            // the header of one with the segments of the other
            CORE::CDynamicBuffer otherHeader( sealed );
            memcpy( otherHeader.GetBufferPtr(), again.GetConstBufferPtr(), first );
            ASSERT_TRUE( TFormat::RESULT_SEGMENT_DAMAGED == OpenBuffer( otherHeader, key, opened ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The writer refuses what it cannot seal and a second Begin while writing" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            CORE::CDynamicBuffer sealed;
            CORE::CDynamicBufferAccess output( sealed );
            AUTH::CSealedFileWriter writer;
            ASSERT_TRUE( TFormat::RESULT_INVALID_ARGUMENT == writer.Begin( output, GUCEF_NULL, GUCEF_NULL, 0 ) );
            ASSERT_TRUE( TFormat::RESULT_INVALID_ARGUMENT == writer.Begin( output, key, GUCEF_NULL, 0, TFormat::MinSegmentSize - 1 ) );
            ASSERT_TRUE( TFormat::RESULT_INVALID_ARGUMENT == writer.Begin( output, key, GUCEF_NULL, 0, TFormat::MaxSegmentSize + 1 ) );
            CORE::CDynamicBuffer large;
            large.SetDataSize( TFormat::MaxContextSize + 1 );
            ASSERT_TRUE( TFormat::RESULT_INVALID_ARGUMENT == writer.Begin( output, key, large.GetConstBufferPtr(), large.GetDataSize() ) );
            ASSERT_TRUE( TFormat::RESULT_INVALID_ARGUMENT == writer.Write( "x", 1 ) );
            REQUIRE_TRUE( TFormat::RESULT_OK == writer.Begin( output, key, GUCEF_NULL, 0, SmallSegment ) );
            ASSERT_TRUE( writer.IsWriting() );
            ASSERT_TRUE( TFormat::RESULT_INVALID_ARGUMENT == writer.Begin( output, key, GUCEF_NULL, 0, SmallSegment ) );
            ASSERT_TRUE( writer.GetPlaintextDigestHex().IsNULLOrEmpty() );
            ASSERT_TRUE( TFormat::RESULT_OK == writer.Finish() );
            ASSERT_FALSE( writer.IsWriting() );
            ASSERT_TRUE( TFormat::RESULT_INVALID_ARGUMENT == writer.Write( "x", 1 ) );
            ASSERT_TRUE( writer.GetPlaintextDigestHex() == AUTH::CAuthCrypto::Sha256Hex( "", 0 ) );

            CORE::CDynamicBuffer notSealed = ContextBytes( "plain text, not a sealed file at all, long enough for a header ...." );
            CORE::CDynamicBuffer opened;
            ASSERT_TRUE( TFormat::RESULT_NOT_SEALED_FILE == OpenBuffer( notSealed, key, opened ) );
            CORE::CDynamicBuffer empty;
            ASSERT_TRUE( TFormat::RESULT_NOT_SEALED_FILE == OpenBuffer( empty, key, opened ) );
            CORE::CDynamicBuffer magicOnly;
            magicOnly.Append( TFormat::Magic, sizeof( TFormat::Magic ) );
            ASSERT_TRUE( TFormat::RESULT_TRUNCATED == OpenBuffer( magicOnly, key, opened ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A sealed file of the file system is replaced atomically, for the owner only, and an aborted write leaves the old one" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            CORE::CString dir = MakeTestDirectory( "sealed_atomic" );
            REQUIRE_TRUE( CORE::CreateDirs( dir ) );
            const CORE::CString path = CORE::CombinePath( dir, "object.sealed" );
            const CORE::CString temporary = AUTH::CSealedFileWriter::GetTemporaryPath( path );
            ASSERT_TRUE( AUTH::CSealedFileWriter::IsTemporaryPath( temporary ) );
            ASSERT_FALSE( AUTH::CSealedFileWriter::IsTemporaryPath( path ) );
            ASSERT_FALSE( AUTH::CSealedFileWriter::IsTemporaryPath( ".tmp" ) );

            CORE::CDynamicBuffer first = MakePlaintext( 5000, 21 );
            {
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.BeginFile( path, key, context.C_String(), context.Length(), SmallSegment ) );
                ASSERT_TRUE( CORE::FileExists( temporary ) );
                ASSERT_FALSE( CORE::FileExists( path ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Write( first.GetConstBufferPtr(), first.GetDataSize() ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Finish() );
            }
            ASSERT_TRUE( CORE::FileExists( path ) );
            ASSERT_FALSE( CORE::FileExists( temporary ) );
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
            struct stat info;
            ASSERT_TRUE( 0 == stat( path.C_String(), &info ) && 0600 == ( info.st_mode & 0777 ) );
            #endif
            CORE::CDynamicBuffer before;
            REQUIRE_TRUE( before.LoadContentFromFile( path ) );

            // aborted, and left by a writer that went away without finishing: the old file stays, the temporary file goes
            {
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.BeginFile( path, key, context.C_String(), context.Length(), SmallSegment ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Write( first.GetConstBufferPtr(), 3000 ) );
                writer.Abort();
            }
            {
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.BeginFile( path, key, context.C_String(), context.Length(), SmallSegment ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Write( first.GetConstBufferPtr(), 3000 ) );
            }
            ASSERT_FALSE( CORE::FileExists( temporary ) );
            CORE::CDynamicBuffer after;
            REQUIRE_TRUE( after.LoadContentFromFile( path ) );
            ASSERT_TRUE( SameBytes( before, after ) );

            // a temporary file left by a crash is replaced by the next write of the path
            ASSERT_TRUE( CORE::WriteFileAtomically( temporary, "partial", 7 ) );
            CORE::CDynamicBuffer second = MakePlaintext( 70, 22 );
            {
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.BeginFile( path, key, context.C_String(), context.Length(), SmallSegment ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Write( second.GetConstBufferPtr(), second.GetDataSize() ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Finish() );
            }
            ASSERT_FALSE( CORE::FileExists( temporary ) );
            AUTH::CSealedFileReader reader;
            CORE::CDynamicBuffer expected = ContextBytes( context.C_String() );
            REQUIRE_TRUE( TFormat::RESULT_OK == reader.BeginFile( path, key, &expected ) );
            CORE::CDynamicBuffer opened;
            CORE::CDynamicBufferAccess output( opened );
            ASSERT_TRUE( TFormat::RESULT_OK == reader.UnsealTo( output ) );
            ASSERT_TRUE( SameBytes( second, opened ) );
            reader.End();
            ASSERT_TRUE( TFormat::RESULT_IO_ERROR == reader.BeginFile( CORE::CombinePath( dir, "missing.sealed" ), key ) );

            // a writer told the digest of its content never moves other content into place
            CORE::CDynamicBuffer kept;
            REQUIRE_TRUE( kept.LoadContentFromFile( path ) );
            UInt8 digest[ 32 ];
            CORE::CSha256::Hash( first.GetConstBufferPtr(), first.GetDataSize(), digest );
            {
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.BeginFile( path, key, context.C_String(), context.Length(), SmallSegment ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.ExpectPlaintextDigest( digest ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Write( second.GetConstBufferPtr(), second.GetDataSize() ) );
                ASSERT_TRUE( TFormat::RESULT_DIGEST_MISMATCH == writer.Finish() );
                ASSERT_TRUE( writer.GetPlaintextDigestHex().IsNULLOrEmpty() );
            }
            ASSERT_FALSE( CORE::FileExists( temporary ) );
            CORE::CDynamicBuffer unchanged;
            REQUIRE_TRUE( unchanged.LoadContentFromFile( path ) );
            ASSERT_TRUE( SameBytes( kept, unchanged ) );
            {
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.BeginFile( path, key, context.C_String(), context.Length(), SmallSegment ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.ExpectPlaintextDigest( digest ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Write( first.GetConstBufferPtr(), first.GetDataSize() ) );
                ASSERT_TRUE( TFormat::RESULT_OK == writer.Finish() );
            }
            REQUIRE_TRUE( TFormat::RESULT_OK == reader.BeginFile( path, key, &expected ) );
            opened.SetDataSize( 0 );
            CORE::CDynamicBufferAccess secondOutput( opened );
            ASSERT_TRUE( TFormat::RESULT_OK == reader.UnsealTo( secondOutput ) );
            ASSERT_TRUE( SameBytes( first, opened ) );
            reader.End();
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A 64 MiB file is sealed and opened in 1 MiB segments without being held in memory" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            CORE::CString dir = MakeTestDirectory( "sealed_large" );
            REQUIRE_TRUE( CORE::CreateDirs( dir ) );
            const CORE::CString path = CORE::CombinePath( dir, "large.sealed" );
            const UInt64 total = 64ULL * 1024 * 1024 + 123;
            const UInt32 block = 65536;
            CORE::CDynamicBuffer piece;
            piece.SetBufferSize( block );

            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
            const bool measured = ResetPeakRss();
            const UInt64 peakBefore = ReadPeakRssKiB();
            #endif

            CORE::CSha256 expectedHash;
            UInt8 writerDigest[ 32 ];
            {
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.BeginFile( path, key, context.C_String(), context.Length() ) );
                UInt64 done = 0;
                while ( done < total )
                {
                    UInt32 count = total - done < block ? (UInt32) ( total - done ) : block;
                    FillPattern( static_cast< UInt8* >( piece.GetBufferPtr() ), count, done, 31 );
                    expectedHash.Update( piece.GetConstBufferPtr(), count );
                    REQUIRE_TRUE( TFormat::RESULT_OK == writer.Write( piece.GetConstBufferPtr(), count ) );
                    done += count;
                }
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Finish() );
                ASSERT_TRUE( total == writer.GetPlaintextSize() );
                ASSERT_TRUE( writer.GetPlaintextDigest( writerDigest ) );
            }
            UInt8 expected[ 32 ];
            expectedHash.Final( expected );
            ASSERT_TRUE( 0 == memcmp( expected, writerDigest, 32 ) );
            ASSERT_TRUE( (Int64) TFormat::GetSealedSize( total, TFormat::DefaultSegmentSize, context.Length() ) == (Int64) CORE::FileSize( path ) );

            AUTH::CSealedFileReader reader;
            REQUIRE_TRUE( TFormat::RESULT_OK == reader.BeginFile( path, key ) );
            ASSERT_TRUE( TFormat::DefaultSegmentSize == reader.GetSegmentSize() );
            ASSERT_TRUE( total == reader.GetSize() );
            CHashingSink sink;
            ASSERT_TRUE( TFormat::RESULT_OK == reader.UnsealTo( sink ) );
            ASSERT_TRUE( total == sink.GetCount() );
            UInt8 opened[ 32 ];
            sink.Final( opened );
            ASSERT_TRUE( 0 == memcmp( expected, opened, 32 ) );
            UInt8 readerDigest[ 32 ];
            ASSERT_TRUE( reader.GetPlaintextDigest( readerDigest ) && 0 == memcmp( expected, readerDigest, 32 ) );
            reader.End();

            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
            if ( measured && peakBefore > 0 )
            {
                const UInt64 peakAfter = ReadPeakRssKiB();
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SealedFileTest: peak resident set before " << peakBefore << " KiB, after " << peakAfter << " KiB" );
                // a writer and a reader hold two segments each: far below the 64 MiB of the file
                ASSERT_TRUE( peakAfter < peakBefore + 16 * 1024 );
            }
            #endif
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The AEAD key reaches the codec as a link, never as a copy in a variant; one codec instance serves a whole file" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            // the parameter refers to the caller's key: no heap copy that CVariant would free without wiping
            CORE::CValueList params;
            AUTH::CAuthCrypto::LinkKeyParameter( key, params );
            REQUIRE_TRUE( params.HasKey( "key" ) );
            const CORE::CVariant& linked = params.GetValue( "key" );
            ASSERT_TRUE( linked.IsDynamicMemoryLinked() && !linked.OwnsDynamicMemory() );
            ASSERT_TRUE( static_cast< const void* >( key ) == linked.AsVoidPtr() );
            ASSERT_TRUE( TFormat::KeySize == linked.ByteSize( false ) );
            CORE::CICodecInstancePtr aead;
            ASSERT_TRUE( AUTH::CAuthCrypto::CreateAead( key, aead ) && !aead.IsNULL() );
            ASSERT_FALSE( AUTH::CAuthCrypto::CreateAead( GUCEF_NULL, aead ) );
            ASSERT_TRUE( aead.IsNULL() );

            // the instance form gives what the key form gives
            REQUIRE_TRUE( AUTH::CAuthCrypto::CreateAead( key, aead ) );
            UInt8 nonce[ AUTH::CAuthCrypto::NonceSize ];
            memset( nonce, 5, sizeof( nonce ) );
            CORE::CDynamicBuffer byKey;
            CORE::CDynamicBuffer byInstance;
            REQUIRE_TRUE( AUTH::CAuthCrypto::AeadSeal( key, nonce, "aad", 3, "message", 7, byKey ) );
            REQUIRE_TRUE( AUTH::CAuthCrypto::AeadSeal( *aead, nonce, "aad", 3, "message", 7, byInstance ) );
            ASSERT_TRUE( SameBytes( byKey, byInstance ) );
            CORE::CDynamicBuffer opened;
            ASSERT_TRUE( AUTH::CAuthCrypto::AeadOpen( *aead, nonce, "aad", 3, byKey.GetConstBufferPtr(), byKey.GetDataSize(), opened ) && 7 == opened.GetDataSize() );
            ASSERT_FALSE( AUTH::CAuthCrypto::AeadOpen( *aead, nonce, "aaX", 3, byKey.GetConstBufferPtr(), byKey.GetDataSize(), opened ) );
            aead.Unlink();

            // a codec instance per segment allocates per segment: the writer and the reader of 40 segments allocate no
            // more than those of 4, because one instance and two buffers made at Begin() serve the whole file
            if ( !CORETEST::IsAllocationCountingAvailable() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SealedFileTest: allocations are not counted here: " << CORETEST::GetAllocationCountingUnavailableReason() );
            }
            else
            {
                const CORE::CDynamicBuffer small = MakePlaintext( 4 * SmallSegment + 1, 41 );
                const CORE::CDynamicBuffer large = MakePlaintext( 40 * SmallSegment + 1, 42 );
                CORE::CDynamicBuffer sealedSmall;
                CORE::CDynamicBuffer sealedLarge;
                sealedSmall.SetBufferSize( (UInt32) TFormat::GetSealedSize( small.GetDataSize(), SmallSegment, context.Length() ) );
                sealedLarge.SetBufferSize( (UInt32) TFormat::GetSealedSize( large.GetDataSize(), SmallSegment, context.Length() ) );
                bool okSmall = false;
                bool okLarge = false;
                CountSealAllocations( small, key, context, sealedSmall, okSmall );    // warm up: first use of the codec
                const UInt32 sealSmall = CountSealAllocations( small, key, context, sealedSmall, okSmall );
                const UInt32 sealLarge = CountSealAllocations( large, key, context, sealedLarge, okLarge );
                ASSERT_TRUE( okSmall && okLarge );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SealedFileTest: allocations to seal 4 segments " << sealSmall << ", 40 segments " << sealLarge );
                ASSERT_TRUE( sealLarge == sealSmall );

                CORE::CDynamicBuffer plainSmall;
                CORE::CDynamicBuffer plainLarge;
                plainSmall.SetBufferSize( small.GetDataSize() );
                plainLarge.SetBufferSize( large.GetDataSize() );
                const UInt32 openSmall = CountOpenAllocations( sealedSmall, key, plainSmall, okSmall );
                const UInt32 openLarge = CountOpenAllocations( sealedLarge, key, plainLarge, okLarge );
                ASSERT_TRUE( okSmall && okLarge && SameBytes( small, plainSmall ) && SameBytes( large, plainLarge ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SealedFileTest: allocations to open 4 segments " << openSmall << ", 40 segments " << openLarge );
                ASSERT_TRUE( openLarge == openSmall );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A read error of the input is RESULT_IO_ERROR for the writer and the reader, never the end of the input or damage" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            const CORE::CDynamicBuffer plain = MakePlaintext( 3 * SmallSegment + 1, 43 );

            // the writer: an input that fails inside a segment and one that fails at the byte read ahead
            UInt32 failures[ 3 ] = { 10, 2 * SmallSegment, 3 * SmallSegment };
            for ( UInt32 f=0; f<3; ++f )
            {
                CORE::CDynamicBuffer sealed;
                CORE::CDynamicBufferAccess output( sealed );
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Begin( output, key, context.C_String(), context.Length(), SmallSegment ) );
                CFailingInput input( plain, failures[ f ] );
                UInt64 taken = 0;
                ASSERT_TRUE( TFormat::RESULT_IO_ERROR == writer.WriteFrom( input, GUCEF_UINT64MAX, &taken ) );
                ASSERT_TRUE( failures[ f ] == taken );
                ASSERT_TRUE( TFormat::RESULT_IO_ERROR == writer.Finish() );
                ASSERT_FALSE( writer.IsWriting() );
            }
            // the same input without a failure ends with Eof(): taken whole
            {
                CORE::CDynamicBuffer sealed;
                CORE::CDynamicBufferAccess output( sealed );
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Begin( output, key, context.C_String(), context.Length(), SmallSegment ) );
                CFailingInput input( plain, plain.GetDataSize() );
                UInt64 taken = 0;
                ASSERT_TRUE( TFormat::RESULT_OK == writer.WriteFrom( input, GUCEF_UINT64MAX, &taken ) && plain.GetDataSize() == taken );
                ASSERT_TRUE( TFormat::RESULT_OK == writer.Finish() );
            }

            // the reader: a failure in the header, in the context, inside a segment, at a segment boundary and at the byte
            // read ahead after a whole segment
            CORE::CDynamicBuffer sealed;
            REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, sealed ) );
            const UInt32 headerSize = TFormat::GetHeaderSize( context.Length() );
            UInt32 readFailures[ 6 ] = { 4, TFormat::FixedHeaderSize + 3, headerSize + 7, SegmentOffset( context.Length(), SmallSegment, 1 ),
                                         SegmentOffset( context.Length(), SmallSegment, 1 ) - 1, SegmentOffset( context.Length(), SmallSegment, 3 ) + 5 };
            for ( UInt32 f=0; f<6; ++f )
            {
                CFailingInput input( sealed, readFailures[ f ] );
                AUTH::CSealedFileReader reader;
                TFormat::EResult result = reader.Begin( input, key );
                if ( TFormat::RESULT_OK == result )
                {
                    CORE::CDynamicBuffer opened;
                    CORE::CDynamicBufferAccess output( opened );
                    result = reader.UnsealTo( output );
                }
                ASSERT_TRUE( TFormat::RESULT_IO_ERROR == result );
                ASSERT_TRUE( TFormat::RESULT_IO_ERROR == reader.GetResult() );
            }
            {
                CFailingInput input( sealed, sealed.GetDataSize() );
                AUTH::CSealedFileReader reader;
                REQUIRE_TRUE( TFormat::RESULT_OK == reader.Begin( input, key ) );
                CORE::CDynamicBuffer opened;
                CORE::CDynamicBufferAccess output( opened );
                ASSERT_TRUE( TFormat::RESULT_OK == reader.UnsealTo( output ) && SameBytes( plain, opened ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A reader that failed is not at Eof(): a consumer that reads until Eof() never takes the authentic prefix for the file" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        try
        {
            const CORE::CDynamicBuffer plain = MakePlaintext( 3 * SmallSegment + 1, 44 );
            CORE::CDynamicBuffer sealed;
            REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, sealed ) );
            static_cast< UInt8* >( sealed.GetBufferPtr() )[ SegmentOffset( context.Length(), SmallSegment, 2 ) + 3 ] ^= 0x01;
            CORE::CDynamicBufferAccess input( sealed );
            AUTH::CSealedFileReader reader;
            REQUIRE_TRUE( TFormat::RESULT_OK == reader.Begin( input, key ) );
            // the generic loop of a CIOAccess consumer
            CORE::CDynamicBuffer collected;
            UInt8 block[ 50 ];
            UInt32 rounds = 0;
            while ( !reader.Eof() && rounds++ < 100 )
            {
                const UInt32 count = reader.Read( block, 1, sizeof( block ) );
                collected.Append( block, count );
                if ( count < sizeof( block ) )
                    break;
            }
            ASSERT_TRUE( collected.GetDataSize() == 2 * SmallSegment );
            ASSERT_FALSE( reader.Eof() );
            ASSERT_FALSE( reader.IsValid() );
            ASSERT_FALSE( reader.IsComplete() );
            ASSERT_TRUE( TFormat::RESULT_SEGMENT_DAMAGED == reader.GetResult() );
            ASSERT_TRUE( 0 == reader.Read( block, 1, sizeof( block ) ) );
            ASSERT_FALSE( reader.Eof() );
            // a new reading starts afresh
            REQUIRE_TRUE( TFormat::RESULT_OK == SealToBuffer( plain, key, context, SmallSegment, 0, sealed ) );
            CORE::CDynamicBufferAccess again( sealed );
            REQUIRE_TRUE( TFormat::RESULT_OK == reader.Begin( again, key ) );
            ASSERT_FALSE( reader.Eof() );
            CORE::CDynamicBuffer whole;
            CORE::CDynamicBufferAccess wholeOutput( whole );
            ASSERT_TRUE( TFormat::RESULT_OK == reader.UnsealTo( wholeOutput ) && reader.Eof() && SameBytes( plain, whole ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Finish() of a file of the file system syncs its directory after the move and fails when it cannot" )
        GUCEF_TESTFW_SKIP_IF( !AUTH::CAuthCrypto::IsAeadAvailable(), "The xchacha20-poly1305 codec is not available" );
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        try
        {
            CORE::CString dir = MakeTestDirectory( "sealed_dirsync" );
            REQUIRE_TRUE( CORE::CreateDirs( dir ) );
            const CORE::CString path = CORE::CombinePath( dir, "object.sealed" );
            const CORE::CDynamicBuffer plain = MakePlaintext( 200, 45 );
            {
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.BeginFile( path, key, context.C_String(), context.Length(), SmallSegment ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Write( plain.GetConstBufferPtr(), plain.GetDataSize() ) );
                // write and search permission only: the rename works, the directory cannot be opened for its sync
                REQUIRE_TRUE( 0 == chmod( dir.C_String(), 0300 ) );
                const TFormat::EResult result = writer.Finish();
                REQUIRE_TRUE( 0 == chmod( dir.C_String(), 0700 ) );
                if ( 0 != geteuid() )
                {
                    ASSERT_TRUE( TFormat::RESULT_IO_ERROR == result );
                    ASSERT_TRUE( writer.GetPlaintextDigestHex().IsNULLOrEmpty() );
                }
            }
            // with the directory readable again the same write completes
            {
                AUTH::CSealedFileWriter writer;
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.BeginFile( path, key, context.C_String(), context.Length(), SmallSegment ) );
                REQUIRE_TRUE( TFormat::RESULT_OK == writer.Write( plain.GetConstBufferPtr(), plain.GetDataSize() ) );
                ASSERT_TRUE( TFormat::RESULT_OK == writer.Finish() );
            }
            AUTH::CSealedFileReader reader;
            REQUIRE_TRUE( TFormat::RESULT_OK == reader.BeginFile( path, key ) );
            CORE::CDynamicBuffer opened;
            CORE::CDynamicBufferAccess output( opened );
            ASSERT_TRUE( TFormat::RESULT_OK == reader.UnsealTo( output ) && SameBytes( plain, opened ) );
            reader.End();
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        #else
        GUCEF_TESTFW_SKIP( "the directory permissions of the test are those of POSIX" );
        #endif
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The sealed size saturates for sizes near 2^64 instead of wrapping to a small number" )
        try
        {
            ASSERT_TRUE( GUCEF_UINT64MAX == TFormat::GetSealedSize( GUCEF_UINT64MAX, TFormat::MinSegmentSize, TFormat::MaxContextSize ) );
            ASSERT_TRUE( GUCEF_UINT64MAX == TFormat::GetSealedSize( GUCEF_UINT64MAX - 10, TFormat::DefaultSegmentSize, 0 ) );
            ASSERT_TRUE( GUCEF_UINT64MAX == TFormat::GetSealedSize( GUCEF_UINT64MAX - 100000, TFormat::DefaultSegmentSize, 40 ) );
            const UInt64 large = 1ULL << 50;
            ASSERT_TRUE( (UInt64) TFormat::GetHeaderSize( 40 ) + large + ( large / TFormat::DefaultSegmentSize ) * TFormat::TagSize == TFormat::GetSealedSize( large, TFormat::DefaultSegmentSize, 40 ) );
            ASSERT_TRUE( (UInt64) TFormat::GetHeaderSize( 0 ) + TFormat::TagSize == TFormat::GetSealedSize( 0, TFormat::DefaultSegmentSize, 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
