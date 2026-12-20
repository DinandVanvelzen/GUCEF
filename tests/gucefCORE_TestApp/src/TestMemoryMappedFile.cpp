/*
 *  gucefCORE_TestApp: Test application for the gucefCORE library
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

#ifndef GUCEF_CORE_CMEMORYMAPPEDFILE_H
#include "gucefCORE_CMemoryMappedFile.h"
#define GUCEF_CORE_CMEMORYMAPPEDFILE_H
#endif /* GUCEF_CORE_CMEMORYMAPPEDFILE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestMemoryMappedFile.h"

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

/** the byte of the test file at a position: not periodic over the page sizes */
static UInt8
ByteAt( UInt64 position )
{
    return (UInt8) ( ( position * 2654435761u ) >> 13 );
}

/*-------------------------------------------------------------------------*/

static bool
WriteTestFile( const CORE::CString& path, UInt32 size )
{
    GUCEF::vector< UInt8 > content( size );
    for ( UInt32 i = 0; i < size; ++i )
        content[ i ] = ByteAt( i );
    CORE::CFileAccess file( path, "wb" );
    if ( !file.Opened() )
        return false;
    return size == 0 || size == file.Write( &content[ 0 ], 1, size );
}

/*-------------------------------------------------------------------------*/

static bool
ViewHasContent( const CORE::CMemoryMappedFile::TViewPtr& view, UInt64 offset, UInt64 size )
{
    if ( view.IsNULL() || view->GetSize() != size || view->GetFileOffset() != offset )
        return false;
    const UInt8* bytes = static_cast< const UInt8* >( view->GetData() );
    for ( UInt64 i = 0; i < size; ++i )
        if ( bytes[ i ] != ByteAt( offset + i ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** a task of the task manager that maps and reads at places of the file */
class CMapReader : public CORE::CTaskConsumer
{
    public:

    CMapReader( const CORE::CMemoryMappedFile& file, UInt64 fileSize, UInt32 seed )
        : CORE::CTaskConsumer()
        , m_file( file ), m_fileSize( fileSize ), m_seed( seed ), m_rounds( 0 ), m_failures( 0 ), m_done( false )
    {
    }

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestMemoryMappedFile::CMapReader"; }

    virtual void OnTaskEnded( CORE::CTaskPtr, bool ) GUCEF_VIRTUAL_OVERRIDE { m_done.Store( true ); }

    virtual bool OnTaskCycle( CORE::CTaskPtr ) GUCEF_VIRTUAL_OVERRIDE
    {
        UInt32 x = m_seed;
        for ( int i = 0; i < 400; ++i )
        {
            x = x * 1664525u + 1013904223u;
            const UInt64 offset = ( x >> 4 ) % m_fileSize;
            x = x * 1664525u + 1013904223u;
            UInt64 size = 1 + ( ( x >> 4 ) % 70000 );
            if ( size > m_fileSize - offset )
                size = m_fileSize - offset;
            if ( !ViewHasContent( m_file.MapView( offset, size ), offset, size ) )
                ++m_failures;
            ++m_rounds;
        }
        return true;
    }

    const CORE::CMemoryMappedFile& m_file;
    UInt64 m_fileSize;
    UInt32 m_seed;
    UInt32 m_rounds;
    UInt32 m_failures;
    MT::CTAtomic< bool > m_done;
};

typedef CORE::CTSharedPtr< CMapReader, MT::CMutex > TMapReaderPtr;

/*-------------------------------------------------------------------------*/

void
PerformMemoryMappedFileTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING CMemoryMappedFile TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "CMemoryMappedFile" );

    CORE::CString path = CORE::CombinePath( CORE::TempDir(), TESTFW::UniqueTestName( "gucefCORE_TestApp_MemoryMappedFile" ) + ".bin" );
    const UInt32 fileSize = 3 * 65536 + 12345;

    GUCEF_TESTFW_TESTCASE( "Test 1: a file opens, reports its size and maps ranges at, across and between the page boundaries" )
        try
        {
            ASSERT_TRUE( WriteTestFile( path, fileSize ) );

            CORE::CMemoryMappedFile file;
            ASSERT_FALSE( file.IsOpen() );
            ASSERT_TRUE( file.Open( path ) );
            ASSERT_TRUE( file.IsOpen() );
            ASSERT_TRUE( fileSize == file.GetFileSize() );

            const UInt64 granularity = CORE::CMemoryMappedFile::GetMappingGranularity();
            ASSERT_TRUE( granularity >= 4096 );
            ASSERT_TRUE( 0 == ( granularity & ( granularity - 1 ) ) );

            ASSERT_TRUE( ViewHasContent( file.MapView( 0, fileSize ), 0, fileSize ) );
            ASSERT_TRUE( ViewHasContent( file.MapView( 0, 1 ), 0, 1 ) );
            ASSERT_TRUE( ViewHasContent( file.MapView( fileSize - 1, 1 ), fileSize - 1, 1 ) );
            ASSERT_TRUE( ViewHasContent( file.MapView( 1, 100 ), 1, 100 ) );
            ASSERT_TRUE( ViewHasContent( file.MapView( granularity, 500 ), granularity, 500 ) );
            ASSERT_TRUE( ViewHasContent( file.MapView( granularity - 1, 2 ), granularity - 1, 2 ) );
            ASSERT_TRUE( ViewHasContent( file.MapView( granularity + 3, 70000 ), granularity + 3, 70000 ) );
            ASSERT_TRUE( ViewHasContent( file.MapView( 65536 + 77, fileSize - 65536 - 77 ), 65536 + 77, fileSize - 65536 - 77 ) );

            // views that are alive at the same time are independent
            CORE::CMemoryMappedFile::TViewPtr first = file.MapView( 10, 5000 );
            CORE::CMemoryMappedFile::TViewPtr second = file.MapView( 20000, 5000 );
            CORE::CMemoryMappedFile::TViewPtr third = file.MapView( 10, 5000 );
            ASSERT_TRUE( ViewHasContent( first, 10, 5000 ) );
            ASSERT_TRUE( ViewHasContent( second, 20000, 5000 ) );
            ASSERT_TRUE( ViewHasContent( third, 10, 5000 ) );
            second.Unlink();
            ASSERT_TRUE( ViewHasContent( first, 10, 5000 ) );
            ASSERT_TRUE( ViewHasContent( third, 10, 5000 ) );

            // the hints change nothing about the content
            first->PrefetchHint();
            ASSERT_TRUE( ViewHasContent( first, 10, 5000 ) );
            third->DiscardHint();
            ASSERT_TRUE( ViewHasContent( third, 10, 5000 ) );

            file.Close();
            ASSERT_FALSE( file.IsOpen() );
            ASSERT_TRUE( 0 == file.GetFileSize() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 2: a view outlives the file object that made it" )
        try
        {
            CORE::CMemoryMappedFile::TViewPtr view;
            {
                CORE::CMemoryMappedFile file;
                ASSERT_TRUE( file.Open( path ) );
                view = file.MapView( 4000, 9000 );
            }
            ASSERT_TRUE( ViewHasContent( view, 4000, 9000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 3: ranges that are not valid, files that cannot be opened" )
        try
        {
            CORE::CMemoryMappedFile file;
            ASSERT_TRUE( file.MapView( 0, 10 ).IsNULL() );                 // not open yet
            ASSERT_TRUE( file.Open( path ) );
            ASSERT_TRUE( file.MapView( 0, 0 ).IsNULL() );                  // empty
            ASSERT_TRUE( file.MapView( fileSize, 1 ).IsNULL() );           // starts at the end
            ASSERT_TRUE( file.MapView( fileSize + 5, 1 ).IsNULL() );       // starts beyond the end
            ASSERT_TRUE( file.MapView( fileSize - 10, 11 ).IsNULL() );     // runs over the end
            ASSERT_TRUE( file.MapView( 1, fileSize ).IsNULL() );
            ASSERT_TRUE( file.MapView( 0xFFFFFFFFFFFFFFF0ull, 0x20 ).IsNULL() );   // the sum wraps
            ASSERT_TRUE( file.MapView( 5, 0xFFFFFFFFFFFFFFFFull ).IsNULL() );
            ASSERT_TRUE( ViewHasContent( file.MapView( 0, fileSize ), 0, fileSize ) );   // and the file is still fine

            CORE::CMemoryMappedFile other;
            ASSERT_FALSE( other.Open( CORE::CombinePath( CORE::TempDir(), "gucefCORE_TestApp_NoSuchFile.bin" ) ) );
            ASSERT_FALSE( other.IsOpen() );
            ASSERT_FALSE( other.Open( CORE::TempDir() ) );                 // a directory is not a file
            ASSERT_FALSE( other.IsOpen() );

            // opening again replaces the file that was open
            ASSERT_TRUE( other.Open( path ) );
            ASSERT_TRUE( other.Open( path ) );
            ASSERT_TRUE( fileSize == other.GetFileSize() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 4: a file of one byte and a file that is empty" )
        try
        {
            CORE::CString smallPath = CORE::CombinePath( CORE::TempDir(), TESTFW::UniqueTestName( "gucefCORE_TestApp_MemoryMappedFile_Small" ) + ".bin" );
            ASSERT_TRUE( WriteTestFile( smallPath, 1 ) );
            CORE::CMemoryMappedFile small;
            ASSERT_TRUE( small.Open( smallPath ) );
            ASSERT_TRUE( 1 == small.GetFileSize() );
            ASSERT_TRUE( ViewHasContent( small.MapView( 0, 1 ), 0, 1 ) );
            ASSERT_TRUE( small.MapView( 0, 2 ).IsNULL() );
            small.Close();

            ASSERT_TRUE( WriteTestFile( smallPath, 0 ) );
            ASSERT_TRUE( small.Open( smallPath ) );
            ASSERT_TRUE( 0 == small.GetFileSize() );
            ASSERT_TRUE( small.MapView( 0, 1 ).IsNULL() );
            small.Close();
            CORE::DeleteFile( smallPath );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 5: many threads map and read at the same time" )
        try
        {
            CORE::CMemoryMappedFile file;
            ASSERT_TRUE( file.Open( path ) );

            // the threads are tasks of the task manager, like every thread
            CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "MemoryMappedFileTests" );
            const UInt32 threadCount = 4;
            TMapReaderPtr readers[ threadCount ];
            for ( UInt32 i = 0; i < threadCount; ++i )
            {
                readers[ i ] = TMapReaderPtr( GUCEF_NEW CMapReader( file, fileSize, 17 + 31 * i ) );
                ASSERT_FALSE( threadPool->StartTaskWithConsumer( readers[ i ] ).HasNoFuture() );
            }
            UInt32 failures = 0, rounds = 0;
            for ( UInt32 i = 0; i < threadCount; ++i )
            {
                for ( Int32 waited = 0; !readers[ i ]->m_done.Load() && waited < 60000; waited += 5 )
                    MT::PrecisionDelay( 5 );
                ASSERT_TRUE( readers[ i ]->m_done.Load() );
                rounds += readers[ i ]->m_rounds;
                failures += readers[ i ]->m_failures;
            }
            ASSERT_TRUE( rounds > 0 );
            ASSERT_TRUE( 0 == failures );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::DeleteFile( path );
}

/*-------------------------------------------------------------------------*/
