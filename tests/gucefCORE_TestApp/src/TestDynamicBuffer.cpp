/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDynamicBuffer.h"

// a process with little address space left shows what a buffer does that cannot grow
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    #if defined( __SANITIZE_ADDRESS__ ) || defined( __SANITIZE_THREAD__ )
        #define TESTDYNAMICBUFFER_SANITIZED
    #elif defined( __has_feature )
        #if __has_feature( address_sanitizer ) || __has_feature( thread_sanitizer )
            #define TESTDYNAMICBUFFER_SANITIZED
        #endif
    #endif
    #if !defined( TESTDYNAMICBUFFER_SANITIZED )
        #include <stdio.h>
        #include <unistd.h>
        #include <sys/resource.h>
        #define TESTDYNAMICBUFFER_CAN_LIMIT_MEMORY
    #endif
#endif

using namespace GUCEF;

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

namespace {

/** Appends count bytes one at a time, returns how often the buffer size changed */
UInt32
AppendBytesOneByOne( CORE::CDynamicBuffer& buffer, UInt32 count )
{
    UInt32 sizeChanges = 0;
    UInt32 lastBufferSize = buffer.GetBufferSize();
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt8 value = (UInt8) ( i % 251 );
        if ( 1 != buffer.Append( &value, 1 ) )
            break;
        if ( buffer.GetBufferSize() != lastBufferSize )
        {
            ++sizeChanges;
            lastBufferSize = buffer.GetBufferSize();
        }
    }
    return sizeChanges;
}

bool
HasPattern( const CORE::CDynamicBuffer& buffer, UInt32 count )
{
    if ( buffer.GetDataSize() != count )
        return false;
    const UInt8* bytes = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );
    for ( UInt32 i=0; i<count; ++i )
        if ( bytes[ i ] != (UInt8) ( i % 251 ) )
            return false;
    return true;
}

/** Whether the buffer still is the one of 16 bytes with the 10 bytes "0123456789" as data */
bool
IsUnchanged( const CORE::CDynamicBuffer& buffer )
{
    return 16 == buffer.GetBufferSize() && 10 == buffer.GetDataSize() && 0 == memcmp( buffer.GetConstBufferPtr(), "0123456789", 10 );
}

#ifdef TESTDYNAMICBUFFER_CAN_LIMIT_MEMORY

/** Leaves the process 256 MB of address space as long as it exists */
class CMemoryLimit
{
    public:

    CMemoryLimit( void ) : m_limited( false )
    {
        unsigned long pages = 0;
        FILE* statm = fopen( "/proc/self/statm", "r" );
        if ( GUCEF_NULL == statm )
            return;
        bool known = 1 == fscanf( statm, "%lu", &pages );
        fclose( statm );
        if ( !known || 0 != getrlimit( RLIMIT_AS, &m_before ) )
            return;
        struct rlimit limit = m_before;
        limit.rlim_cur = (rlim_t) pages * (rlim_t) sysconf( _SC_PAGESIZE ) + 256 * 1024 * 1024;
        m_limited = 0 == setrlimit( RLIMIT_AS, &limit );
    }

    ~CMemoryLimit()
    {
        if ( m_limited )
            setrlimit( RLIMIT_AS, &m_before );
    }

    bool IsLimited( void ) const { return m_limited; }

    private:

    struct rlimit m_before;
    bool m_limited;
};

#endif /* TESTDYNAMICBUFFER_CAN_LIMIT_MEMORY ? */

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDynamicBufferTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING DynamicBuffer TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "DynamicBuffer" );

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Append does not grow a buffer whose auto enlarge is off" )
    try
    {
        CORE::CDynamicBuffer buffer( 4, false );
        ASSERT_TRUE( 4 == buffer.Append( "abcd", 4 ) );
        ASSERT_TRUE( 0 == buffer.Append( "e", 1 ) );
        ASSERT_TRUE( 4 == buffer.GetDataSize() );
        ASSERT_TRUE( 4 == buffer.GetBufferSize() );
        ASSERT_TRUE( 0 == buffer.Append( "e", 1, false ) );         // appending to the buffer rather than the data as well
        ASSERT_TRUE( 4 == buffer.GetBufferSize() );

        buffer.SetAutoEnlarge( true );
        ASSERT_TRUE( 1 == buffer.Append( "e", 1 ) );
        ASSERT_TRUE( 5 == buffer.GetDataSize() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: The default growth is exact" )
    try
    {
        CORE::CDynamicBuffer buffer;
        ASSERT_TRUE( CORE::CDynamicBuffer::GROWTHSTRATEGY_EXACT == buffer.GetGrowthStrategy() );
        AppendBytesOneByOne( buffer, 1000 );
        ASSERT_TRUE( HasPattern( buffer, 1000 ) );
        ASSERT_TRUE( 1000 == buffer.GetBufferSize() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Geometric growth makes byte by byte appends grow the buffer rarely" )
    try
    {
        CORE::CDynamicBuffer buffer;
        buffer.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
        const UInt32 count = 1024 * 1024;
        UInt32 sizeChanges = AppendBytesOneByOne( buffer, count );
        ASSERT_TRUE( HasPattern( buffer, count ) );
        ASSERT_TRUE( sizeChanges <= 21 );                           // doubling from 1 byte reaches 1 MiB in 21 steps
        ASSERT_TRUE( buffer.GetBufferSize() >= count && buffer.GetBufferSize() <= 2 * count );

        CORE::CDynamicBuffer slower;
        slower.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC, 50 );
        ASSERT_TRUE( 50 == slower.GetGrowthStrategyParam() );
        slower.SetBufferSize( 100 );
        AppendBytesOneByOne( slower, 101 );
        ASSERT_TRUE( 150 == slower.GetBufferSize() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Block growth grows in multiples of the block size" )
    try
    {
        CORE::CDynamicBuffer buffer;
        buffer.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_BLOCKS, 64 );
        ASSERT_TRUE( 1 == buffer.Append( "x", 1 ) );
        ASSERT_TRUE( 64 == buffer.GetBufferSize() );
        AppendBytesOneByOne( buffer, 64 );
        ASSERT_TRUE( 65 == buffer.GetDataSize() );
        ASSERT_TRUE( 128 == buffer.GetBufferSize() );
        ASSERT_TRUE( 3 == buffer.CopyFrom( 200, 3, "abc" ) );       // CopyFrom grows the same way
        ASSERT_TRUE( 256 == buffer.GetBufferSize() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: A buffer access grows its buffer with its own strategy, leaving the buffer's setting as it is" )
    try
    {
        CORE::CDynamicBuffer buffer;
        UInt32 sizeChanges = 0;
        {
            CORE::CDynamicBufferAccess access( buffer, CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
            ASSERT_TRUE( access.HasOwnGrowthStrategy() );
            UInt32 lastBufferSize = buffer.GetBufferSize();
            for ( UInt32 i=0; i<100000; ++i )
            {
                const UInt8 value = (UInt8) ( i % 251 );
                ASSERT_TRUE( 1 == access.Write( &value, 1, 1 ) );
                if ( buffer.GetBufferSize() != lastBufferSize )
                {
                    ++sizeChanges;
                    lastBufferSize = buffer.GetBufferSize();
                }
            }
        }
        ASSERT_TRUE( HasPattern( buffer, 100000 ) );
        ASSERT_TRUE( sizeChanges <= 18 );                                               // doubling from 1 byte passes 100000 at the 18th size
        ASSERT_TRUE( CORE::CDynamicBuffer::GROWTHSTRATEGY_EXACT == buffer.GetGrowthStrategy() );

        // without a strategy of its own the access grows the buffer the buffer's way
        CORE::CDynamicBuffer exact;
        CORE::CDynamicBufferAccess exactAccess( exact );
        ASSERT_FALSE( exactAccess.HasOwnGrowthStrategy() );
        ASSERT_TRUE( 3 == exactAccess.Write( "abc", 1, 3 ) );
        ASSERT_TRUE( 3 == exact.GetBufferSize() );

        exactAccess.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_BLOCKS, 16 );
        ASSERT_TRUE( 1 == exactAccess.Write( "d", 1, 1 ) );
        ASSERT_TRUE( 16 == exact.GetBufferSize() );
        exactAccess.UseBufferGrowthStrategy();
        ASSERT_FALSE( exactAccess.HasOwnGrowthStrategy() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: A clone of a buffer access reads the same data from offset 0 and outlives the original" )
    try
    {
        CORE::CIOAccess* clone = GUCEF_NULL;
        {
            CORE::CDynamicBuffer buffer;
            CORE::CDynamicBufferAccess access( buffer, CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
            for ( UInt32 i=0; i<1000; ++i )
            {
                const UInt8 value = (UInt8) ( i % 251 );
                ASSERT_TRUE( 1 == access.Write( &value, 1, 1 ) );
            }
            MT::CICloneable* cloned = access.Clone();
            ASSERT_TRUE( GUCEF_NULL != cloned );
            clone = dynamic_cast< CORE::CIOAccess* >( cloned );
            ASSERT_TRUE( GUCEF_NULL != clone );
            ASSERT_TRUE( 1000 == access.Tell() );
            ASSERT_TRUE( 0 == clone->Tell() );

            // writes to the clone stay in the clone
            ASSERT_TRUE( 0 == clone->Seek( 0, SEEK_END ) );
            ASSERT_TRUE( 1 == clone->Write( "x", 1, 1 ) );
            ASSERT_TRUE( 1000 == buffer.GetDataSize() );
            ASSERT_TRUE( 0 == clone->Seek( 0, SEEK_SET ) );
        }

        // the original access and its buffer are gone
        ASSERT_TRUE( 1001 == clone->GetSize() );
        bool same = true;
        for ( UInt32 i=0; i<1000 && same; ++i )
        {
            UInt8 value = 0;
            same = 1 == clone->Read( &value, 1, 1 ) && value == (UInt8) ( i % 251 );
        }
        ASSERT_TRUE( same );
        GUCEF_DELETE clone;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Explicit sizing stays exact and the strategy travels with copies, moves and swaps" )
    try
    {
        CORE::CDynamicBuffer buffer;
        buffer.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
        buffer.SetDataSize( 10 );
        ASSERT_TRUE( 10 == buffer.GetBufferSize() );

        CORE::CDynamicBuffer copy( buffer );
        ASSERT_TRUE( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC == copy.GetGrowthStrategy() );

        CORE::CDynamicBuffer other;
        other.Swap( buffer );
        ASSERT_TRUE( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC == other.GetGrowthStrategy() );
        ASSERT_TRUE( CORE::CDynamicBuffer::GROWTHSTRATEGY_EXACT == buffer.GetGrowthStrategy() );

        #ifdef GUCEF_MOVE_SEMANTICS_SUPPORTED
        CORE::CDynamicBuffer moved( GUCEF_MOVE( other ) );
        ASSERT_TRUE( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC == moved.GetGrowthStrategy() );
        ASSERT_TRUE( CORE::CDynamicBuffer::GROWTHSTRATEGY_EXACT == other.GetGrowthStrategy() );
        #endif
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Text without a terminating null becomes a string of exactly the data, nothing beyond it" )
    try
    {
        // the bytes after the data are there in memory, they must not end up in the string
        CORE::CDynamicBuffer buffer;
        buffer.Append( "abcX", 4 );
        buffer.SetDataSize( 3 );
        CORE::CString text = CORE::ToString( buffer );
        ASSERT_TRUE( text == "abc" );
        ASSERT_TRUE( 3 == text.Length() );

        // text with its null terminator in the data keeps working
        CORE::CDynamicBuffer terminated;
        terminated.Append( "abc", 4 );
        ASSERT_TRUE( CORE::ToString( terminated ) == "abc" );

        // a sized string of exactly the text
        CORE::CString sized( "defY", 3, true );
        ASSERT_TRUE( sized == "def" && 3 == sized.Length() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: A buffer without data becomes an empty string, while the typed access to data that is not there is refused" )
    try
    {
        CORE::CDynamicBuffer empty;
        ASSERT_TRUE( CORE::ToString( empty ).IsNULLOrEmpty() );

        CORE::CDynamicBuffer reserved( 16, false );
        ASSERT_TRUE( 0 == reserved.GetDataSize() );
        ASSERT_TRUE( CORE::ToString( reserved ).IsNULLOrEmpty() );

        // typed access needs at least one element of the type in the data: the contract is that it throws otherwise
        bool refused = false;
        try
        {
            empty.AsConstTypePtr< char >();
        }
        catch ( const CORE::CDynamicBuffer::EIllegalCast& )
        {
            refused = true;
        }
        ASSERT_TRUE( refused );

        refused = false;
        CORE::CDynamicBuffer two;
        two.Append( "ab", 2 );
        try
        {
            two.AsConstTypePtr< UInt32 >();
        }
        catch ( const CORE::CDynamicBuffer::EIllegalCast& )
        {
            refused = true;
        }
        ASSERT_TRUE( refused );
        ASSERT_TRUE( GUCEF_NULL != two.AsConstTypePtr< char >( 1 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Downshift moves the data to the front and reads nothing past the data" )
    try
    {
        // 10 bytes of data in a buffer of 16, the 6 bytes after the data are sentinels
        CORE::CDynamicBuffer buffer( 16, false );
        buffer.CopyFrom( 16, "0123456789######" );
        buffer.SetDataSize( 10 );
        ASSERT_TRUE( 16 == buffer.GetBufferSize() );

        ASSERT_TRUE( buffer.Downshift( 3 ) );
        ASSERT_TRUE( 7 == buffer.GetDataSize() );
        ASSERT_TRUE( 0 == memcmp( buffer.GetConstBufferPtr(), "3456789", 7 ) );

        // What was after the data was not read: no sentinel moved into the bytes the data left
        const char* raw = buffer.AsConstTypePtr< char >();
        for ( UInt32 i=7; i<10; ++i )
            ASSERT_TRUE( '#' != raw[ i ] );
        ASSERT_TRUE( 0 == memcmp( raw + 10, "######", 6 ) );

        // A shift larger than half the data, and one of all of it
        ASSERT_TRUE( buffer.Downshift( 5 ) );
        ASSERT_TRUE( 2 == buffer.GetDataSize() && 0 == memcmp( buffer.GetConstBufferPtr(), "89", 2 ) );
        ASSERT_TRUE( buffer.Downshift( 2 ) );
        ASSERT_TRUE( 0 == buffer.GetDataSize() );
        ASSERT_FALSE( buffer.Downshift( 1 ) );

        // Data that fills the buffer exactly: reading past it would leave the allocation
        CORE::CDynamicBuffer full( 8, false );
        full.CopyFrom( 8, "abcdefgh" );
        ASSERT_TRUE( 8 == full.GetDataSize() && 8 == full.GetBufferSize() );
        ASSERT_TRUE( full.Downshift( 3 ) );
        ASSERT_TRUE( 5 == full.GetDataSize() && 0 == memcmp( full.GetConstBufferPtr(), "defgh", 5 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Appending nothing, also from a null pointer and to a buffer without memory, changes nothing" )
    try
    {
        // an empty field or payload is appended as a null pointer of size 0: no copy may be made of it
        CORE::CDynamicBuffer empty;
        ASSERT_TRUE( 0 == empty.Append( GUCEF_NULL, 0 ) );
        ASSERT_TRUE( 0 == empty.GetDataSize() );
        ASSERT_TRUE( 0 == empty.Append( GUCEF_NULL, 0, false ) );
        ASSERT_TRUE( 0 == empty.GetDataSize() );

        CORE::CDynamicBuffer some;
        some.CopyFrom( 3, "abc" );
        ASSERT_TRUE( 0 == some.Append( GUCEF_NULL, 0 ) );
        ASSERT_TRUE( 3 == some.GetDataSize() && 0 == memcmp( some.GetConstBufferPtr(), "abc", 3 ) );
        ASSERT_TRUE( 2 == some.Append( "de", 2 ) );
        ASSERT_TRUE( 5 == some.GetDataSize() && 0 == memcmp( some.GetConstBufferPtr(), "abcde", 5 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Room is claimed only where the buffer owns it, and claiming extends the data size without ever reducing it" )
    try
    {
        CORE::CDynamicBuffer buffer( 16, false );
        ASSERT_TRUE( 0 == buffer.GetDataSize() && 16 == buffer.GetBufferSize() );
        const UInt8* base = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );

        ASSERT_TRUE( base + 4 == buffer.TryClaimRoom( 4, 6 ) );
        ASSERT_TRUE( 10 == buffer.GetDataSize() );
        ASSERT_TRUE( base == buffer.TryClaimRoom( 0, 2 ) );         // claiming inside the data leaves its size
        ASSERT_TRUE( 10 == buffer.GetDataSize() );

        // one byte too many, an offset beyond the end, and a sum that does not fit 32 bits
        ASSERT_TRUE( GUCEF_NULL == buffer.TryClaimRoom( 12, 5 ) );
        ASSERT_TRUE( GUCEF_NULL == buffer.TryClaimRoom( 16, 1 ) );
        ASSERT_TRUE( GUCEF_NULL == buffer.TryClaimRoom( 17, 1 ) );
        ASSERT_TRUE( GUCEF_NULL == buffer.TryClaimRoom( 17, 0 ) );
        ASSERT_TRUE( GUCEF_NULL == buffer.TryClaimRoom( 8, 0xFFFFFFFC ) );
        ASSERT_TRUE( GUCEF_NULL == buffer.TryClaimRoom( 0xFFFFFFFC, 8 ) );
        ASSERT_TRUE( 10 == buffer.GetDataSize() && 16 == buffer.GetBufferSize() );

        // an exact fit, and nothing at the end
        ASSERT_TRUE( base + 12 == buffer.TryClaimRoom( 12, 4 ) );
        ASSERT_TRUE( 16 == buffer.GetDataSize() );
        ASSERT_TRUE( base + 16 == buffer.TryClaimRoom( 16, 0 ) );
        ASSERT_TRUE( 16 == buffer.GetDataSize() && 16 == buffer.GetBufferSize() );

        // a buffer linked to memory of someone else gives no room and stays linked
        const char external[] = "abcdefgh";
        CORE::CDynamicBuffer linked;
        linked.LinkTo( external, 8 );
        ASSERT_TRUE( GUCEF_NULL == linked.TryClaimRoom( 0, 4 ) );
        ASSERT_TRUE( GUCEF_NULL == linked.TryClaimRoom( 8, 0 ) );
        ASSERT_TRUE( linked.IsLinked() && 8 == linked.GetDataSize() && 8 == linked.GetBufferSize() );
        ASSERT_TRUE( external == linked.GetConstBufferPtr() );

        // a buffer without memory
        CORE::CDynamicBuffer empty;
        ASSERT_TRUE( GUCEF_NULL == empty.TryClaimRoom( 0, 1 ) );
        ASSERT_TRUE( GUCEF_NULL == empty.TryClaimRoom( 0, 0 ) );
        ASSERT_TRUE( 0 == empty.GetDataSize() && 0 == empty.GetBufferSize() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Bytes are written only where offset and size together fit the buffer, a refused write changes nothing" )
    try
    {
        for ( UInt32 enlarge=0; enlarge<2; ++enlarge )
        {
            CORE::CDynamicBuffer buffer( 16, 1 == enlarge );
            ASSERT_TRUE( 10 == buffer.CopyFrom( 0, 10, "0123456789" ) );
            ASSERT_TRUE( IsUnchanged( buffer ) );

            // sums that do not fit 32 bits
            ASSERT_TRUE( 0 == buffer.CopyFrom( 0xFFFFFFFF, 1, "abcdefgh" ) );
            ASSERT_TRUE( 0 == buffer.CopyFrom( 0xFFFFFFFC, 8, "abcdefgh" ) );
            ASSERT_TRUE( 0 == buffer.CopyFrom( 0xFFFFFFF8, 8, "abcdefgh" ) );
            ASSERT_TRUE( 0 == buffer.CopyFrom( 8, 0xFFFFFFFC, "abcdefgh" ) );
            ASSERT_TRUE( 0 == buffer.CopyFrom( 1, 0xFFFFFFFF, "abcdefgh" ) );
            ASSERT_TRUE( 0 == buffer.Append( "abcdefgh", 0xFFFFFFFF ) );
            ASSERT_TRUE( 0 == buffer.Append( "abcdefgh", 0xFFFFFFF6 ) );
            ASSERT_TRUE( 0 == buffer.Append( "abcdefgh", 0xFFFFFFFF, false ) );
            ASSERT_TRUE( 0 == buffer.Append( "abcdefgh", 0xFFFFFFF0, false ) );
            ASSERT_TRUE( IsUnchanged( buffer ) );

            // an exact fit
            ASSERT_TRUE( 6 == buffer.CopyFrom( 10, 6, "abcdef" ) );
            ASSERT_TRUE( 16 == buffer.GetBufferSize() && 16 == buffer.GetDataSize() && 0 == memcmp( buffer.GetConstBufferPtr(), "0123456789abcdef", 16 ) );
            buffer.SetDataSize( 10 );
            ASSERT_TRUE( 6 == buffer.Append( "ABCDEF", 6 ) );
            ASSERT_TRUE( 16 == buffer.GetBufferSize() && 16 == buffer.GetDataSize() && 0 == memcmp( buffer.GetConstBufferPtr(), "0123456789ABCDEF", 16 ) );
            buffer.SetDataSize( 10 );

            // one byte more
            if ( 0 == enlarge )
            {
                ASSERT_TRUE( 0 == buffer.CopyFrom( 10, 7, "abcdefg" ) );
                ASSERT_TRUE( 0 == buffer.CopyFrom( 16, 1, "a" ) );
                ASSERT_TRUE( 0 == buffer.CopyFrom( 0x80000000, 0x7FFFFFFF, "a" ) );
                ASSERT_TRUE( 0 == buffer.Append( "abcdefg", 7 ) );
                ASSERT_TRUE( IsUnchanged( buffer ) );
            }
            else
            {
                ASSERT_TRUE( 7 == buffer.CopyFrom( 10, 7, "abcdefg" ) );
                ASSERT_TRUE( 17 == buffer.GetBufferSize() && 17 == buffer.GetDataSize() && 0 == memcmp( buffer.GetConstBufferPtr(), "0123456789abcdefg", 17 ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: A single byte is reached only where the buffer has it or can grow to have it" )
    try
    {
        CORE::CDynamicBuffer buffer( 16, false );
        ASSERT_TRUE( 10 == buffer.CopyFrom( 0, 10, "0123456789" ) );
        buffer.SetUByte( 16, 1 );
        buffer.SetChar( 16, 'a' );
        buffer.SetUByte( 0xFFFFFFFF, 1 );
        buffer.SetChar( 0xFFFFFFFF, 'a' );
        ASSERT_TRUE( IsUnchanged( buffer ) );
        UInt32 refused = 0;
        static const UInt32 indices[] = { 16, 0xFFFFFFFF };
        for ( UInt32 i=0; i<2; ++i )
        {
            try { buffer.GetUByte( indices[ i ] ) = 1; } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
            try { buffer.GetChar( indices[ i ] ) = 1; } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
        }
        ASSERT_TRUE( 4 == refused && IsUnchanged( buffer ) );
        try { buffer[ 0xFFFFFFFF ] = 1; } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
        ASSERT_TRUE( 5 == refused && IsUnchanged( buffer ) );

        buffer.SetUByte( 15, 'f' );
        ASSERT_TRUE( 16 == buffer.GetDataSize() && 16 == buffer.GetBufferSize() && 'f' == buffer.GetUByte( 15 ) && 'f' == buffer.GetChar( 15 ) );
        buffer[ 16 ] = 'g';     // grows whatever auto enlarge says
        ASSERT_TRUE( 17 == buffer.GetDataSize() && 17 == buffer.GetBufferSize() && 'g' == buffer.GetChar( 16 ) );

        CORE::CDynamicBuffer growing;
        growing.SetUByte( 0, 'a' );
        growing.SetChar( 1, 'b' );
        growing.GetUByte( 2 ) = 'c';
        growing.GetChar( 3 ) = 'd';
        ASSERT_TRUE( 4 == growing.GetDataSize() && 0 == memcmp( growing.GetConstBufferPtr(), "abcd", 4 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: Bytes are read only where offset and size together fit the data" )
    try
    {
        CORE::CDynamicBuffer buffer( 16, true );
        ASSERT_TRUE( 10 == buffer.CopyFrom( 0, 10, "0123456789" ) );
        char target[ 32 ];
        memset( target, 'x', sizeof( target ) );
        ASSERT_TRUE( 4 == buffer.CopyTo( 6, 4, target ) && 0 == memcmp( target, "6789x", 5 ) );
        ASSERT_TRUE( 4 == buffer.CopyTo( 6, 5, target ) && 0 == memcmp( target, "6789x", 5 ) );
        ASSERT_TRUE( 4 == buffer.CopyTo( 6, 0xFFFFFFFC, target ) && 0 == memcmp( target, "6789x", 5 ) );
        ASSERT_TRUE( 0 == buffer.CopyTo( 10, 1, target ) );
        ASSERT_TRUE( 0 == buffer.CopyTo( 11, 0xFFFFFFFF, target ) );
        ASSERT_TRUE( 0 == buffer.CopyTo( 0xFFFFFFFF, 2, target ) );
        ASSERT_TRUE( 0 == memcmp( target, "6789x", 5 ) );

        ASSERT_TRUE( 4 == buffer.Find( "45", 2, 2 ) );
        ASSERT_TRUE( -1 == buffer.Find( "45", 2, 9 ) );
        ASSERT_TRUE( -1 == buffer.Find( "45", 0xFFFFFFFE, 2 ) );
        ASSERT_TRUE( -1 == buffer.Find( "45", 0xFFFFFFFF, 1 ) );
        ASSERT_TRUE( -1 == buffer.Find( "45", 2, 0xFFFFFFFF ) );
        ASSERT_TRUE( 4 == buffer.FindPerElement( "45", 1, 2 ) );
        ASSERT_TRUE( -1 == buffer.FindPerElement( "45", 0x80000001, 2 ) );
        ASSERT_TRUE( -1 == buffer.FindPerElement( "45", 1, 2, 0xFFFFFFFF ) );

        // from one buffer into another
        CORE::CDynamicBuffer other;
        ASSERT_TRUE( 4 == other.CopyFrom( buffer, 0, 4, 6 ) && 0 == memcmp( other.GetConstBufferPtr(), "6789", 4 ) );
        ASSERT_TRUE( 0 == other.CopyFrom( buffer, 0, 17, 0 ) );
        ASSERT_TRUE( 0 == other.CopyFrom( buffer, 0, 7, 10 ) );
        ASSERT_TRUE( 0 == other.CopyFrom( buffer, 0, 8, 0xFFFFFFFC ) );
        ASSERT_TRUE( 4 == other.GetDataSize() );

        ASSERT_TRUE( 0 == memcmp( buffer.AsConstTypePtr< char >( 6, 4 ), "6789", 4 ) );
        UInt32 refused = 0;
        try { buffer.AsConstTypePtr< char >( 6, 5 ); } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
        try { buffer.AsConstTypePtr< char >( 6, 0xFFFFFFFC ); } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
        try { buffer.AsConstTypePtr< char >( 0xFFFFFFFC, 6 ); } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
        try { buffer.ReadValue< UInt32 >( 7 ); } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
        try { buffer.ReadValue< UInt32 >( 0xFFFFFFFE ); } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
        ASSERT_TRUE( 5 == refused );
        ASSERT_TRUE( 0 == memcmp( buffer.AsConstTypePtr< UInt32 >( 6 ), "6789", 4 ) );

        ASSERT_TRUE( 4 == buffer.AsVariant( 6 ).ByteSize() );
        ASSERT_TRUE( 0 == buffer.AsVariant( 11 ).ByteSize() );
        ASSERT_TRUE( 0 == buffer.AsVariant( 0xFFFFFFFF ).ByteSize() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: What is read from a resource is put after the data there is" )
    try
    {
        CORE::CDynamicBuffer source;
        for ( UInt32 i=0; i<5000; ++i )
            source.SetUByte( i, (UInt8) ( ( i + 3 ) % 251 ) );
        CORE::CDynamicBuffer target;
        UInt8 start[] = { 0, 1, 2 };
        ASSERT_TRUE( 3 == target.Append( start, 3 ) );
        CORE::CDynamicBufferAccess access( source );
        ASSERT_TRUE( 5000 == target.Append( access ) );
        ASSERT_TRUE( HasPattern( target, 5003 ) && 5003 == target.GetBufferSize() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #ifdef TESTDYNAMICBUFFER_CAN_LIMIT_MEMORY
    GUCEF_TESTFW_TESTCASE( "DynamicBuffer: A buffer that cannot grow keeps its size and its content" )
    try
    {
        const UInt32 tooMuch = 0xF0000000;
        CORE::CDynamicBuffer buffer( 16, true );
        ASSERT_TRUE( 10 == buffer.CopyFrom( 0, 10, "0123456789" ) );
        const char external[] = "0123456789";
        CORE::CDynamicBuffer linked;
        linked.LinkTo( external, tooMuch );     // more than there is, the copy fails before it reads any of it
        bool unchanged = true;
        bool limited = false;
        UInt32 refused = 0;
        {
            CMemoryLimit limit;
            limited = limit.IsLimited();
            if ( limited )
            {
                buffer.SetDataSize( tooMuch );
                unchanged = unchanged && IsUnchanged( buffer );
                unchanged = unchanged && !buffer.SetBufferSize( tooMuch ) && IsUnchanged( buffer );
                unchanged = unchanged && 0 == buffer.CopyFrom( tooMuch, 4, "abcd" ) && IsUnchanged( buffer );
                unchanged = unchanged && 0 == buffer.Append( external, tooMuch ) && IsUnchanged( buffer );
                unchanged = unchanged && 0 == buffer.Append( external, tooMuch, false ) && IsUnchanged( buffer );
                buffer.SetUByte( tooMuch, 1 );
                unchanged = unchanged && IsUnchanged( buffer );
                try { buffer[ tooMuch ] = 1; } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
                unchanged = unchanged && IsUnchanged( buffer );

                // no private copy of what a buffer is linked to: it stays linked and nothing is written there
                linked.SetUByte( 0, 'x' );
                linked.SetDataSize( 5 );
                linked.SetBytes( 'x' );
                unchanged = unchanged && 0 == linked.CopyFrom( 0, 1, "x" ) && 0 == linked.Append( "x", 1 ) && !linked.Downshift( 1 ) && GUCEF_NULL == linked.GetBufferPtr();
                try { linked.GetUByte( 0 ) = 'x'; } catch ( const CORE::CDynamicBuffer::EIllegalCast& ) { ++refused; }
            }
        }
        ASSERT_TRUE( limited );
        ASSERT_TRUE( unchanged );
        ASSERT_TRUE( 2 == refused );
        ASSERT_TRUE( linked.IsLinked() && tooMuch == linked.GetDataSize() && external == linked.GetConstBufferPtr() );
        ASSERT_TRUE( 0 == memcmp( external, "0123456789", 11 ) );
        ASSERT_TRUE( 6 == buffer.Append( "abcdef", 6 ) && 16 == buffer.GetDataSize() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    #endif /* TESTDYNAMICBUFFER_CAN_LIMIT_MEMORY ? */
}

/*-------------------------------------------------------------------------*/
